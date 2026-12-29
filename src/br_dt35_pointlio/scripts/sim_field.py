#!/usr/bin/env python3
"""br_dt35_pointlio 定位链闭环仿真（不接雷达、不接真车）

仿真驱动的是【真实节点】：chassis_odom_global / dt35_solver / laser_ctrl，
只把两路物理输入换成合成数据：

  /aft_mapped_to_init  Point-LIO 位姿 = 真值 ∘ 漂移，再反算成 camera_init 下的 body 位姿
                       （含雷达安装外参、轴系重映射，和车上完全同一条链）
  /dt35/ranges         8 路测距 = 按 field_layout.yaml 的墙面/圆柱做射线求交，
                       带墙面高度过滤（低于传感器的墙看不见），带 5 mm 噪声

然后按脚本轨迹逐区检查硬性指标：
  1. 地面启动格：DT35 解经 /tr/reanchor 进入雷达节点后，/radar/chassis_odom_raw
     本身就等于 DT35 解；start 阶段输出与真值误差收敛。
  2. 上 L1：z 从 0.11 升到 0.71，地面功能区失效；L1 重试区 retry 硬覆盖。
  3. L1 融合区 br_fusion：门限融合，输出误差下降且无跳变。
  4. 回到地面启动格：不会再触发 retry（BR 只在 L1 重试）。

SIM_LIO_FEEDBACK=1 模式（LIO 反馈链路验证）：
  节点按反馈模式启动（lio_feedback_enabled=true、publish_feedback_pose=true、
  use_radar_prior_in_cost=false、enable_dt35_feedback=true），额外校验：
    · /dt35/pose_map 的 x/y/ψ 与 /dt35/pose 一致，协方差对角线为正；
    · /dt35/pose_for_lio 经 T_map_cam * T_BC 反算回 map 后与 /dt35/pose 一致；
    · yaw_fixed 时 yaw 方差为大值（不可用标记）；
    · br_fusion 内 laser_ctrl 输出与 /radar/chassis_odom_raw 无额外常量偏移（C_ 未被修改）。

用法（先 source 工作空间，节点从 install 里启动）：
    source /opt/ros/humble/setup.bash && source install/setup.bash
    python3 src/br_dt35_pointlio/scripts/sim_field.py
    SIM_LIO_FEEDBACK=1 python3 src/br_dt35_pointlio/scripts/sim_field.py
"""

import math
import os
import signal
import subprocess
import sys
import tempfile
import time

import yaml

import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from geometry_msgs.msg import PoseWithCovarianceStamped
from std_msgs.msg import Float32MultiArray
from br_dt35_pointlio.msg import CalibStatus, ChassisPose, Dt35Pose

# ==============================================================================
# 与 launch 一致的常量

TEAM_COLOR = "red"                 # 红队：启动区内侧方块 (-5.15, +4.35)
START_INWARD = float(os.environ.get("SIM_START_INWARD", "0.10"))  # 向场内挪 [m]
START_TRUTH = (-5.15 + START_INWARD, 4.35 - START_INWARD)  # 真值：内侧 700x700 方块中心向场内挪 0.1 m
INITIAL = (-4.90, 4.10)            # 开机时“猜”的位姿（launch 里填的值，故意偏约 0.21 m）
GROUND_Z = 0.11                    # 地面底盘中心高度
L1_Z = 0.71                        # L1 底盘中心高度（0.6 + 0.11）
INITIAL_YAW_DEG = 0.0

# 雷达安装外参（与 br launch 默认值一致；仿真自己也要用它把真值反算成 Point-LIO 位姿）
MOUNT_RPY_DEG = (0.0, 0.0, 90.0)   # br launch 当前值
LIDAR_XYZ = (0.196, 0.072, 0.047)
TRIM_XYZ = (-0.011, -0.02329, 0.04412)

# 8 路 DT35 安装：x,y,z,yaw_deg,enabled（与 launch 的 DT35_SPECS 一致：4-7 实测，0-3 未装）
DT35_SPECS = [
    (-0.25, 0.35, 0.05, 90.0, False),
    (-0.35, 0.25, 0.05, 180.0, False),
    (-0.35, -0.25, 0.05, 180.0, False),
    (-0.25, -0.35, 0.05, -90.0, False),
    (0.21085, -0.305, -0.075, -90.0, True),
    (0.305, -0.21085, -0.075, 0.0, True),
    (0.305, 0.21085, -0.075, 0.0, True),
    (0.21085, 0.305, -0.075, 90.0, True),
]

# 反馈模式允许发布 /dt35/pose_map 的区域（与 launch 的 feedback_regions 一致）
FEEDBACK_REGIONS = ["br_fusion"]

MAX_RANGE = 5.0                    # DT35 量程上限 [m]，与 dt35_solver 的 max_range 一致
MIN_RANGE = 0.05                   # 近端盲区 [m]；5 m 外或 5 cm 内主控直接发 -1
RANGE_NOISE = 0.005                # 测距噪声 std [m]

# 雷达漂移：每走 1 m 累积的误差（模拟 Point-LIO 的缓慢漂移）
DRIFT_POS_PER_M = 0.004
DRIFT_YAW_PER_M = 0.0008

DT = 0.02                          # 仿真节拍 50 Hz

# SIM_QUICK=1 时只跑“地面启动 -> 上 L1 -> L1 重试”，用于快速迭代
PLAN_QUICK = [
    ("hold", 3.0, "start"),
    ("move", (-3.4, 2.5, GROUND_Z, 0.0), 0.8, "去坡道"),
    ("move", (-2.9, 2.5, L1_Z, 0.0), 0.5, "上 L1"),
    ("move", (2.55, 1.85, L1_Z, 0.0), 0.9, "去 L1 重试区"),
    ("hold", 3.0, "retry"),
]

# ==============================================================================
# 轨迹：(hold, 秒, 阶段名) / (move, (x, y, z, ψrad), 速度, 阶段名)
PLAN = [
    ("hold", 3.0, "start"),                       # 地面内侧启动格 + 静止
    ("move", (-3.4, 2.5, GROUND_Z, 0.0), 0.8, "去坡道"),
    ("move", (-2.9, 2.5, L1_Z, 0.0), 0.5, "上 L1"),
    ("move", (2.55, 1.85, L1_Z, 0.0), 0.9, "去 L1 重试区"),
    ("hold", 3.0, "retry"),                       # L1 700x700 重试区
    ("move", (2.25, 1.2, L1_Z, 0.0), 0.5, "进 L1 融合区"),
    ("move", (2.25, 0.75, L1_Z, 0.0), 0.5, "L1 融合区中心"),
    ("hold", 3.0, "br_fusion"),                   # 给定红方融合区 x∈[1.5,3], y∈[0,1.5]
    ("move", (2.5, 2.5, L1_Z, 0.0), 0.7, "离开融合区"),
    ("hold", 2.0, "free"),                        # L1 非功能区，检查保持
    ("move", (-2.5, 2.5, L1_Z, 0.0), 0.7, "绕过 L2 北侧"),
    ("move", (-2.9, 0.5, L1_Z, 0.0), 0.7, "去 L1 坡道"),
    ("move", (-3.1, 0.5, GROUND_Z, 0.0), 0.5, "下 L1"),
    ("move", (START_TRUTH[0], START_TRUTH[1], GROUND_Z, 0.0), 0.8, "回地面启动格"),
    ("hold", 3.0, "ground_return"),               # 回到地面启动格，不应触发 retry
]


# ==============================================================================
# 小工具
def wrap(a):
    return math.remainder(a, 2.0 * math.pi)


def compose(a, b):
    c, s = math.cos(a[2]), math.sin(a[2])
    return (a[0] + c * b[0] - s * b[1], a[1] + s * b[0] + c * b[1], wrap(a[2] + b[2]))


def quat_mul(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (
        aw * bx + ax * bw + ay * bz - az * by,
        aw * by - ax * bz + ay * bw + az * bx,
        aw * bz + ax * by - ay * bx + az * bw,
        aw * bw - ax * bx - ay * by - az * bz,
    )


def quat_from_rpy(r, p, y):
    cr, sr = math.cos(0.5 * r), math.sin(0.5 * r)
    cp, sp = math.cos(0.5 * p), math.sin(0.5 * p)
    cy, sy = math.cos(0.5 * y), math.sin(0.5 * y)
    return (
        sr * cp * cy - cr * sp * sy,
        cr * sp * cy + sr * cp * sy,
        cr * cp * sy - sr * sp * cy,
        cr * cp * cy + sr * sp * sy,
    )


def quat_to_rot(q):
    x, y, z, w = q
    return [
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)],
    ]


def mat_mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(3)) for j in range(3)] for i in range(3)]


def mat_t(a):
    return [[a[j][i] for j in range(3)] for i in range(3)]


def mat_vec(a, v):
    return [sum(a[i][k] * v[k] for k in range(3)) for i in range(3)]


def rot_z(angle):
    c, s = math.cos(angle), math.sin(angle)
    return [[c, -s, 0.0], [s, c, 0.0], [0.0, 0.0, 1.0]]


def tf_mul(a, b):
    Ra, ta = a
    Rb, tb = b
    t = [ta[i] + mat_vec(Ra, tb)[i] for i in range(3)]
    return (mat_mul(Ra, Rb), t)


def tf_inv(tf):
    R, t = tf
    Rt = mat_t(R)
    return (Rt, [-v for v in mat_vec(Rt, t)])


def build_T_BC():
    """底盘 -> body(IMU) 的安装变换，与 chassis_odom_global 一致"""
    q_axis = quat_from_rpy(0.0, 0.0, -0.5 * math.pi)
    q_mount = quat_from_rpy(*[math.radians(a) for a in MOUNT_RPY_DEG])
    R_BC = quat_to_rot(quat_mul(q_axis, q_mount))
    t_BC = mat_vec(R_BC, [-LIDAR_XYZ[0], -LIDAR_XYZ[1], -LIDAR_XYZ[2]])
    t_BC = [t_BC[i] + TRIM_XYZ[i] for i in range(3)]
    return (R_BC, t_BC)


# ==============================================================================
# 场地几何：射线求交（与 dt35_solver::predictRange 同一套模型）
class Scene:
    def __init__(self, path):
        with open(path, "r", encoding="utf-8") as f:
            cfg = yaml.safe_load(f)
        self.walls = [tuple(map(float, w)) for w in cfg["walls"]]
        self.circles = [tuple(map(float, c)) for c in cfg["circles"]]
        self.half_extent = float(cfg["field"]["half_extent"])

    @staticmethod
    def _ray_segment(ox, oy, dx, dy, seg):
        x1, y1, x2, y2, _h = seg
        rx, ry = x2 - x1, y2 - y1
        den = dx * ry - dy * rx
        if abs(den) < 1e-9:
            return None
        wx, wy = x1 - ox, y1 - oy
        t = (wx * ry - wy * rx) / den
        u = (wx * dy - wy * dx) / den
        if t <= 1e-6 or u < -1e-9 or u > 1.0 + 1e-9:
            return None
        return t

    @staticmethod
    def _ray_circle(ox, oy, dx, dy, cir):
        cx, cy, r, _h = cir
        fx, fy = ox - cx, oy - cy
        b = 2.0 * (dx * fx + dy * fy)
        c = fx * fx + fy * fy - r * r
        disc = b * b - 4.0 * c
        if disc < 0.0:
            return None
        sq = math.sqrt(disc)
        for t in (0.5 * (-b - sq), 0.5 * (-b + sq)):
            if t > 1e-6:
                return t
        return None

    def range_of(self, spec, x, y, psi, z):
        sx, sy, sz, syaw_deg, enabled = spec
        if not enabled:
            return float("nan")
        sensor_z = z + sz
        syaw = math.radians(syaw_deg)
        sp, cp = math.sin(psi), math.cos(psi)
        ca, sa = math.cos(syaw), math.sin(syaw)
        ox = x + sx * sp + sy * cp
        oy = y - sx * cp + sy * sp
        dx = ca * sp + sa * cp
        dy = -ca * cp + sa * sp

        best = None
        for w in self.walls:
            if w[4] < sensor_z:
                continue
            t = self._ray_segment(ox, oy, dx, dy, w)
            if t is not None and (best is None or t < best):
                best = t
        for c in self.circles:
            if c[3] < sensor_z:
                continue
            t = self._ray_circle(ox, oy, dx, dy, c)
            if t is not None and (best is None or t < best):
                best = t
        if best is None or best > MAX_RANGE or best < MIN_RANGE:
            return float("nan")
        return best


# ==============================================================================
# 轨迹采样
def build_timeline():
    t = 0.0
    x, y, z, psi = START_TRUTH[0], START_TRUTH[1], GROUND_Z, 0.0
    samples = []   # (t, x, y, z, psi, v)
    phases = []    # dict(name, kind, t0, t1)
    dist = []      # 累计行程（与 samples 对齐）

    plan = PLAN_QUICK if os.environ.get("SIM_QUICK", "") else PLAN
    for item in plan:
        if item[0] == "hold":
            dur, name = item[1], item[2]
            t0 = t
            n = max(1, int(round(dur / DT)))
            for _ in range(n):
                samples.append((t, x, y, z, psi, 0.0))
                t += DT
            phases.append(dict(name=name, kind="hold", t0=t0, t1=t))
        else:
            (tx, ty, tz, tpsi), speed, name = item[1], item[2], item[3]
            t0 = t
            x0, y0, z0, p0 = x, y, z, psi
            d = math.hypot(tx - x0, ty - y0)
            n = max(1, int(round(max(d / speed, 0.4) / DT)))
            for i in range(1, n + 1):
                u = i / n
                x = x0 + (tx - x0) * u
                y = y0 + (ty - y0) * u
                z = z0 + (tz - z0) * u
                psi = wrap(p0 + wrap(tpsi - p0) * u)
                samples.append((t, x, y, z, psi, speed))
                t += DT
            phases.append(dict(name=name, kind="move", t0=t0, t1=t))

    acc = 0.0
    prev = None
    for s in samples:
        if prev is not None:
            acc += math.hypot(s[1] - prev[1], s[2] - prev[2])
        dist.append(acc)
        prev = s
    return samples, phases, dist


# ==============================================================================
class SimDriver(Node):
    def __init__(self, scene, samples, phases, dist):
        super().__init__("dt35_sim_driver")
        self.scene = scene
        self.samples = samples
        self.phases = phases
        self.dist = dist
        self.idx = 0
        self.t_start = self.get_clock().now()

        self.pub_odom = self.create_publisher(Odometry, "/aft_mapped_to_init", 50)
        self.pub_ranges = self.create_publisher(Float32MultiArray, "/dt35/ranges", 50)
        self.create_subscription(ChassisPose, "/global/chassis_odom", self.on_out, 20)
        self.create_subscription(Odometry, "/radar/chassis_odom_raw", self.on_raw, 50)
        self.create_subscription(CalibStatus, "/tr/calib_status", self.on_status, 20)
        self.create_subscription(Dt35Pose, "/dt35/pose", self.on_dt35, 20)
        self.create_subscription(PoseWithCovarianceStamped, "/dt35/pose_map",
                                 self.on_pose_map, 20)
        self.create_subscription(PoseWithCovarianceStamped, "/dt35/pose_for_lio",
                                 self.on_pose_for_lio, 20)

        self.out = None
        self.raw = None
        self.status = None
        self.dt35 = None
        self.pose_map = None
        self.pose_map_time = 0.0
        self.pose_for_lio = None
        self.pose_for_lio_time = 0.0
        self.rec = []          # 每帧快照
        self.done = False
        self.prev_out = None

        # Point-LIO 位姿 = 真值 ∘ 漂移 ⇒ 反算 body 位姿要用 T_BC 的逆
        self.R_BC, self.t_BC = build_T_BC()
        self.R_CB = mat_t(self.R_BC)
        self.t_CB = mat_vec(self.R_CB, [-v for v in self.t_BC])

        self.create_timer(DT, self.tick)

    # ---------------- 订阅 ----------------
    def on_out(self, msg):
        # ChassisPose：yaw_deg 是 RPY 的 θ，场地航向 ψ = θ + 90°
        self.out = (msg.x, msg.y, msg.z, math.radians(msg.yaw_deg) + 0.5 * math.pi)

    def on_raw(self, msg):
        p, q = msg.pose.pose.position, msg.pose.pose.orientation
        self.raw = (p.x, p.y, p.z, math.atan2(2 * (q.w * q.z + q.x * q.y),
                                              1 - 2 * (q.y * q.y + q.z * q.z)) + 0.5 * math.pi)

    def on_status(self, msg):
        self.status = msg

    def on_dt35(self, msg):
        self.dt35 = msg

    @staticmethod
    def _pose_from_msg(msg):
        p, q = msg.pose.pose.position, msg.pose.pose.orientation
        yaw = math.atan2(2 * (q.w * q.z + q.x * q.y),
                         1 - 2 * (q.y * q.y + q.z * q.z))
        return dict(x=p.x, y=p.y, z=p.z, psi=wrap(yaw + 0.5 * math.pi),
                    q=(q.x, q.y, q.z, q.w), t=(p.x, p.y, p.z),
                    cov=list(msg.pose.covariance),
                    frame=msg.header.frame_id)

    def on_pose_map(self, msg):
        self.pose_map = self._pose_from_msg(msg)
        self.pose_map_time = time.time()

    def on_pose_for_lio(self, msg):
        self.pose_for_lio = self._pose_from_msg(msg)
        self.pose_for_lio_time = time.time()

    # ---------------- 主循环 ----------------
    def tick(self):
        if self.done:
            return
        elapsed = (self.get_clock().now() - self.t_start).nanoseconds * 1e-9
        if self.idx >= len(self.samples):
            self.done = True
            return

        t, x, y, z, psi, v = self.samples[self.idx]
        if t > elapsed:
            return
        self.idx += 1

        d = self.dist[min(self.idx - 1, len(self.dist) - 1)]
        ex = 0.6 * DRIFT_POS_PER_M * d
        ey = 0.8 * DRIFT_POS_PER_M * d
        eyaw = DRIFT_YAW_PER_M * d
        xt, yt, psit = compose((ex, ey, eyaw), (x, y, psi))

        # 底盘中心真值 -> Point-LIO 的 body(IMU) 位姿：T_WB = T_WC * T_BC^-1
        R_WC = rot_z(psit - 0.5 * math.pi)
        R_WB = mat_mul(R_WC, self.R_CB)
        t_WC = [xt, yt, z]
        t_CB = mat_vec(R_WC, self.t_CB)
        t_WB = [t_WC[i] + t_CB[i] for i in range(3)]

        q = self.rot_to_quat(R_WB)
        od = Odometry()
        od.header.stamp = self.get_clock().now().to_msg()
        od.header.frame_id = "camera_init"
        od.child_frame_id = "body"
        od.pose.pose.position.x = t_WB[0]
        od.pose.pose.position.y = t_WB[1]
        od.pose.pose.position.z = t_WB[2]
        od.pose.pose.orientation.x = q[0]
        od.pose.pose.orientation.y = q[1]
        od.pose.pose.orientation.z = q[2]
        od.pose.pose.orientation.w = q[3]
        # 上游约定：twist.linear 是世界系（camera_init）下 body 原点的速度
        od.twist.twist.linear.x = v * math.cos(psi)
        od.twist.twist.linear.y = v * math.sin(psi)
        self.pub_odom.publish(od)

        arr = Float32MultiArray()
        arr.data = [float(self.scene.range_of(s, x, y, psi, z)) for s in DT35_SPECS]
        arr.data = [
            r + (RANGE_NOISE * self.noise(i)) if not math.isnan(r) else r
            for i, r in enumerate(arr.data)
        ]
        self.pub_ranges.publish(arr)

        phase = None
        for ph in self.phases:
            if ph["t0"] <= t < ph["t1"]:
                phase = ph["name"]
                break

        jump = None
        if self.prev_out is not None and self.out is not None:
            jump = math.hypot(self.prev_out[0] - self.out[0], self.prev_out[1] - self.out[1])

        now_wall = time.time()
        pm = self.pose_map if (self.pose_map is not None and
                               now_wall - self.pose_map_time <= 0.25) else None
        pl = self.pose_for_lio if (self.pose_for_lio is not None and
                                   now_wall - self.pose_for_lio_time <= 0.25) else None

        self.rec.append(dict(
            t=t, phase=phase,
            truth=(x, y, psi, z),
            out=self.out, raw=self.raw, status=self.status,
            dt35=(self.dt35.x, self.dt35.y, math.radians(self.dt35.yaw_deg),
                  self.dt35.valid, bool(self.dt35.yaw_fixed)) if self.dt35 is not None else None,
            pose_map=pm, pose_for_lio=pl, od_q=q, od_t=tuple(t_WB),
            jump=jump,
        ))
        self.prev_out = self.out

    _noise_state = 12345

    def noise(self, _i):
        # 简单可复现的伪随机
        self._noise_state = (1103515245 * self._noise_state + 12345) % (2 ** 31)
        return (self._noise_state / 2 ** 31) * 2.0 - 1.0

    @staticmethod
    def rot_to_quat(R):
        tr = R[0][0] + R[1][1] + R[2][2]
        if tr > 0:
            s = math.sqrt(tr + 1.0) * 2
            w = 0.25 * s
            x = (R[2][1] - R[1][2]) / s
            y = (R[0][2] - R[2][0]) / s
            z = (R[1][0] - R[0][1]) / s
        elif R[0][0] > R[1][1] and R[0][0] > R[2][2]:
            s = math.sqrt(1.0 + R[0][0] - R[1][1] - R[2][2]) * 2
            w = (R[2][1] - R[1][2]) / s
            x = 0.25 * s
            y = (R[0][1] + R[1][0]) / s
            z = (R[0][2] + R[2][0]) / s
        elif R[1][1] > R[2][2]:
            s = math.sqrt(1.0 + R[1][1] - R[0][0] - R[2][2]) * 2
            w = (R[0][2] - R[2][0]) / s
            x = (R[0][1] + R[1][0]) / s
            y = 0.25 * s
            z = (R[1][2] + R[2][1]) / s
        else:
            s = math.sqrt(1.0 + R[2][2] - R[0][0] - R[1][1]) * 2
            w = (R[1][0] - R[0][1]) / s
            x = (R[0][2] + R[2][0]) / s
            y = (R[1][2] + R[2][1]) / s
            z = 0.25 * s
        return (x, y, z, w)


# ==============================================================================
def start_nodes(scene_path):
    prefix = subprocess.check_output(
        ["ros2", "pkg", "prefix", "br_dt35_pointlio"], text=True).strip()
    lib = os.path.join(prefix, "lib", "br_dt35_pointlio")
    tmp = tempfile.mkdtemp(prefix="dt35_sim_")
    feedback = os.environ.get("SIM_LIO_FEEDBACK", "") != ""

    common = dict(field_config=scene_path, team_color=TEAM_COLOR,
                  initial_x=INITIAL[0], initial_y=INITIAL[1])
    params = {
        "chassis_odom_global": dict(
            input_odom_topic="/aft_mapped_to_init",
            output_odom_topic="/radar/chassis_odom_raw",
            map_frame_id="map", base_frame_id="base_link",
            camera_init_frame_id="camera_init", publish_rate=50.0,
            initial_x=INITIAL[0], initial_y=INITIAL[1], initial_z=GROUND_Z,
            initial_roll_deg=0.0, initial_pitch_deg=0.0, initial_yaw_deg=INITIAL_YAW_DEG,
            mount_roll_deg=MOUNT_RPY_DEG[0], mount_pitch_deg=MOUNT_RPY_DEG[1],
            mount_yaw_deg=MOUNT_RPY_DEG[2],
            lidar_x=LIDAR_XYZ[0], lidar_y=LIDAR_XYZ[1], lidar_z=LIDAR_XYZ[2],
            trim_x=TRIM_XYZ[0], trim_y=TRIM_XYZ[1], trim_z=TRIM_XYZ[2],
            anchor_on_start=True, anchor_samples=10,
            publish_tf=False, publish_map_to_camera_init_tf=False,
            reanchor_topic="/tr/reanchor",
            dt35_map_pose_topic="/dt35/pose_map",
            dt35_feedback_topic="/dt35/pose_for_lio",
            enable_dt35_feedback=feedback),
        "dt35_solver": dict(
            dt35_specs=[",".join([f"{v:.4f}" for v in s[:4]] + ["true" if s[4] else "false"])
                        for s in DT35_SPECS],
            dt35_index_map=[0, 1, 2, 3, 4, 5, 6, 7],
            publish_rate=200.0, debug_log=os.environ.get("SIM_SOLVER_DEBUG", "") != "",
            use_radar_prior_in_cost=not feedback,
            publish_feedback_pose=feedback,
            feedback_regions=FEEDBACK_REGIONS, **common),
        "laser_ctrl": dict(
            radar_odom_topic="/radar/chassis_odom_raw",
            output_pose_topic="/global/chassis_odom",
            publish_rate=10.0,
            dt35_rate_hz=200.0,
            start_confirm_frames=200,
            confirm_frames=200,
            status_topic="/tr/calib_status",
            reanchor_topic="/tr/reanchor",
            publish_tf=False, lio_feedback_enabled=feedback, **common),
    }

    procs = []
    for name, p in params.items():
        path = os.path.join(tmp, name + ".yaml")
        with open(path, "w", encoding="utf-8") as f:
            yaml.safe_dump({name: {"ros__parameters": p}}, f, allow_unicode=True)
        quiet = os.environ.get("SIM_VERBOSE", "") == ""
        procs.append(subprocess.Popen(
            [os.path.join(lib, name), "--ros-args", "--params-file", path],
            stdout=subprocess.DEVNULL if quiet else None, stderr=subprocess.STDOUT,
            start_new_session=True))
    return procs


def stop_nodes(procs):
    for p in procs:
        if p.poll() is None:
            try:
                os.killpg(os.getpgid(p.pid), signal.SIGTERM)
            except ProcessLookupError:
                pass
    for p in procs:
        try:
            p.wait(timeout=3)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(os.getpgid(p.pid), signal.SIGKILL)
            except ProcessLookupError:
                pass
            p.wait(timeout=3)


# ==============================================================================
def evaluate(rec):
    def seg(name, frac_skip=0.0, frac_len=1.0):
        ph = [r for r in rec if r["phase"] == name]
        if not ph:
            return []
        t0, t1 = ph[0]["t"], ph[-1]["t"]
        span = max(t1 - t0, 1e-6)
        return [r for r in ph
                if t0 + frac_skip * span <= r["t"] <= t0 + frac_len * span]

    def err(rows):
        rows = [r for r in rows if r["out"] is not None]
        if not rows:
            return float("nan"), float("nan")
        exy = sum(math.hypot(r["out"][0] - r["truth"][0], r["out"][1] - r["truth"][1])
                  for r in rows) / len(rows)
        eyaw = sum(abs(wrap(r["out"][3] - r["truth"][2])) for r in rows) / len(rows)
        return exy, math.degrees(eyaw)

    def before_after(rows):
        worst = 0.0
        for r in rows:
            s = r["status"]
            if s is None:
                continue
            worst = max(worst, math.hypot(s.before_x - s.after_x, s.before_y - s.after_y),
                        abs(math.radians(s.before_yaw_deg - s.after_yaw_deg)))
        return worst

    def off_raw(rows):
        rows = [r for r in rows if r["out"] is not None and r["raw"] is not None]
        if not rows:
            return float("nan")
        return sum(math.hypot(r["out"][0] - r["raw"][0], r["out"][1] - r["raw"][1])
                   for r in rows) / len(rows)

    def zerr(rows):
        rows = [r for r in rows if r["out"] is not None]
        if not rows:
            return float("nan")
        return sum(abs(r["out"][2] - r["truth"][3]) for r in rows) / len(rows)

    def trigger(rows):
        seen = []
        for r in rows:
            s = r["status"]
            if s is not None and s.trigger and s.trigger not in seen:
                seen.append(s.trigger)
        return ",".join(seen) if seen else "-"

    def raw_dt35(rows):
        rows = [r for r in rows if r["raw"] is not None and r["dt35"] is not None
                and r["dt35"][3]]
        if not rows:
            return float("nan"), float("nan")
        exy = sum(math.hypot(r["raw"][0] - r["dt35"][0], r["raw"][1] - r["dt35"][1])
                  for r in rows) / len(rows)
        eyaw = sum(abs(wrap(r["raw"][3] - r["dt35"][2])) for r in rows) / len(rows)
        return exy, math.degrees(eyaw)

    def feedback(rows):
        """校验 /dt35/pose_map 与 /dt35/pose_for_lio 的正确性"""
        T_BC = build_T_BC()
        n = 0
        emap_xy = emap_yaw = elio_xy = elio_yaw = 0.0
        cov_ok = True
        frame_ok = True
        for r in rows:
            if r["dt35"] is None or not r["dt35"][3]:
                continue
            pm = r["pose_map"]
            pl = r["pose_for_lio"]
            if pm is None or pl is None or r["raw"] is None:
                continue
            n += 1
            yaw_fixed = r["dt35"][4] if len(r["dt35"]) > 4 else False

            # 1) /dt35/pose_map 与 /dt35/pose 一致
            emap_xy += math.hypot(pm["x"] - r["dt35"][0], pm["y"] - r["dt35"][1])
            emap_yaw += abs(wrap(pm["psi"] - r["dt35"][2]))

            # 2) 协方差：对角线为正；yaw_fixed 时 yaw 方差应为大值
            for c in (pm["cov"], pl["cov"]):
                if not (math.isfinite(c[0]) and math.isfinite(c[7]) and
                        math.isfinite(c[35]) and
                        c[0] > 0.0 and c[7] > 0.0 and c[35] > 0.0):
                    cov_ok = False
                if yaw_fixed and not (c[35] > 1e4 and math.isfinite(c[0])):
                    cov_ok = False
            if pm["frame"] != "map" or pl["frame"] != "camera_init":
                frame_ok = False

            # 3) /dt35/pose_for_lio 反算回 map 系底盘位姿：
            # T_map_cam = T_map_chassis_raw * T_BC^-1 * T_cam_body_raw^-1
            # T_map_chassis = T_map_cam * T_cam_body_fb * T_BC
            T_raw = (rot_z(r["raw"][3] - 0.5 * math.pi),
                     [r["raw"][0], r["raw"][1], r["raw"][2]])
            T_WB_raw = (quat_to_rot(r["od_q"]), list(r["od_t"]))
            T_map_cam = tf_mul(tf_mul(T_raw, tf_inv(T_BC)), tf_inv(T_WB_raw))
            T_WB_fb = (quat_to_rot(pl["q"]), list(pl["t"]))
            R_fb, t_fb = tf_mul(tf_mul(T_map_cam, T_WB_fb), T_BC)
            psi_fb = wrap(math.atan2(R_fb[1][0], R_fb[0][0]) + 0.5 * math.pi)
            elio_xy += math.hypot(t_fb[0] - r["dt35"][0], t_fb[1] - r["dt35"][1])
            elio_yaw += abs(wrap(psi_fb - r["dt35"][2]))

        if n == 0:
            return dict(n=0, map_xy=float("nan"), map_yaw=float("nan"),
                        lio_xy=float("nan"), lio_yaw=float("nan"),
                        cov_ok=False, frame_ok=False)
        return dict(n=n, map_xy=emap_xy / n, map_yaw=math.degrees(emap_yaw / n),
                    lio_xy=elio_xy / n, lio_yaw=math.degrees(elio_yaw / n),
                    cov_ok=cov_ok, frame_ok=frame_ok)

    return dict(seg=seg, err=err, before_after=before_after, off_raw=off_raw,
                trigger=trigger, raw_dt35=raw_dt35, zerr=zerr, feedback=feedback)


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    scene_path = os.path.join(os.path.dirname(here), "config", "field_layout.yaml")
    scene = Scene(scene_path)
    samples, phases, dist = build_timeline()
    feedback_mode = os.environ.get("SIM_LIO_FEEDBACK", "") != ""

    procs = start_nodes(scene_path)
    rclpy.init()
    node = SimDriver(scene, samples, phases, dist)

    print(f"[sim] 轨迹总时长 {samples[-1][0]:.1f} s，累计行程 {dist[-1]:.2f} m，"
          f"队伍={TEAM_COLOR}，真值起点={START_TRUTH}，launch 初值={INITIAL}，"
          f"模式={'lio_feedback' if feedback_mode else 'legacy_C'}")
    try:
        t_end = time.time() + samples[-1][0] + 10.0
        while rclpy.ok() and not node.done and time.time() < t_end:
            rclpy.spin_once(node, timeout_sec=0.05)
    finally:
        node.destroy_node()
        rclpy.shutdown()
        stop_nodes(procs)

    rec = node.rec
    if not rec:
        print("[sim] 没有采到任何数据，检查节点是否正常启动")
        return 1

    f = evaluate(rec)
    rows = []
    fails = []

    if os.environ.get("SIM_DUMP", ""):
        for name in ("retry", "br_fusion", "ground_return"):
            tail = [r for r in rec if r["phase"] == name][-3:]
            for r in tail:
                print(name, "truth", r["truth"], "out", r["out"], "raw", r["raw"],
                      "dt35", r["dt35"])

    def row(stage, e_in, e_set, ba, off, trig, ok, note=""):
        rows.append(dict(stage=stage, e_in=e_in, e_set=e_set, ba=ba, off=off,
                         trig=trig, ok=ok, note=note))
        if not ok:
            fails.append(stage + "：" + note if note else stage)

    # ---- 1. 开机重锚 ----
    boot_in = f["seg"]("start", 0.0, 0.5)
    boot = f["seg"]("start", 0.45, 1.0)
    e_in = f["err"](boot_in)
    e_set = f["err"](boot)
    ba = f["before_after"](boot)
    rdx, rdyaw = f["raw_dt35"](boot)
    ok = e_set[0] < 0.05 and e_set[1] < 2.5 and ba < 0.01 and rdx < 0.02 and rdyaw < 1.0
    row("start(地面启动重锚)", e_in, e_set, ba, f["off_raw"](boot), f["trigger"](boot), ok,
        f"雷达输出 vs DT35 解 {rdx*1000:.1f} mm / {rdyaw:.2f}°，z 误差 {f['zerr'](boot)*1000:.0f} mm")

    # ---- 2. 非校准区 ----
    free = f["seg"]("free", 0.4, 1.0)
    e_set = f["err"](free)
    ba = f["before_after"](free)
    jumps = [r["jump"] for r in free if r["jump"] is not None]
    jump = max(jumps) if jumps else 0.0
    ok = ba < 0.01 and jump < 0.02 and e_set[0] < 0.15
    row("free(L1 非功能区)", e_set, e_set, ba, f["off_raw"](free), f["trigger"](free), ok,
        f"逐帧最大跳变 {jump*1000:.1f} mm，z 误差 {f['zerr'](free)*1000:.0f} mm")

    # ---- 3. L1 融合区 ----
    for name in ("br_fusion",):
        e_in = f["err"](f["seg"](name, 0.0, 0.12))
        settle = f["seg"](name, 0.5, 1.0)
        e_set = f["err"](settle)
        ba = f["before_after"](settle)
        jumps = [r["jump"] for r in settle if r["jump"] is not None]
        jump = max(jumps) if jumps else 0.0
        if feedback_mode:
            fb = f["feedback"](settle)
            off = f["off_raw"](settle)
            ok = (fb["n"] > 0 and fb["map_xy"] < 0.02 and fb["map_yaw"] < 2.0 and
                  fb["lio_xy"] < 0.02 and fb["lio_yaw"] < 2.0 and
                  fb["cov_ok"] and fb["frame_ok"] and off < 0.02 and jump < 0.02)
            row(name + "(反馈)", e_in, e_set, ba, off, f["trigger"](settle), ok,
                f"pose_map-dt35 {fb['map_xy']*1000:.1f}mm/{fb['map_yaw']:.2f}°，"
                f"pose_for_lio 反算 {fb['lio_xy']*1000:.1f}mm/{fb['lio_yaw']:.2f}°，"
                f"n={fb['n']}，cov={'OK' if fb['cov_ok'] else 'BAD'}，"
                f"frame={'OK' if fb['frame_ok'] else 'BAD'}，C_ 未修改={off < 0.02}")
        else:
            ok = (e_set[0] <= e_in[0] + 0.002 or e_set[0] < 0.04) and e_set[1] < 3.0 and jump < 0.02
            row(name, e_in, e_set, ba, f["off_raw"](settle), f["trigger"](settle), ok,
                f"逐帧最大跳变 {jump*1000:.1f} mm，z 误差 {f['zerr'](settle)*1000:.0f} mm")

    # ---- 4. L1 retry ----
    retry = f["seg"]("retry", 0.5, 1.0)
    e_in = f["err"](f["seg"]("retry", 0.0, 0.12))
    e_set = f["err"](retry)
    ba = f["before_after"](retry)
    ok = ba < 0.01 and e_set[0] < 0.05 and e_set[1] < 2.5
    row("retry(L1 重试重锚)", e_in, e_set, ba, f["off_raw"](retry), f["trigger"](retry), ok,
        f"z 误差 {f['zerr'](retry)*1000:.0f} mm")

    # ---- 5. 回到地面启动格：不应再触发 retry ----
    ground = f["seg"]("ground_return", 0.4, 1.0)
    e_set = f["err"](ground)
    ba = f["before_after"](ground)
    jumps = [r["jump"] for r in ground if r["jump"] is not None]
    jump = max(jumps) if jumps else 0.0
    trig = f["trigger"](ground)
    ok = ba < 0.01 and jump < 0.02 and e_set[0] < 0.15 and "retry" not in trig
    row("ground_return(地面不重试)", e_set, e_set, ba, f["off_raw"](ground), trig, ok,
        f"逐帧最大跳变 {jump*1000:.1f} mm")

    print()
    print(f"{'阶段':<18}{'入区 mm/°':>14}{'稳定 mm/°':>14}{'before-after mm':>17}"
          f"{'out-raw mm':>12}  trigger")
    for r in rows:
        print(f"{r['stage']:<18}{r['e_in'][0]*1000:>7.0f}/{r['e_in'][1]:<6.1f}"
              f"{r['e_set'][0]*1000:>8.0f}/{r['e_set'][1]:<5.1f}"
              f"{r['ba']*1000:>14.2f}{r['off']*1000:>12.1f}  {r['trig']:<10}"
              f"{'PASS' if r['ok'] else 'FAIL'}")
        if r["note"]:
            print(f"{'':<18}{r['note']}")
    print()

    ok_global = True
    for name in ("start", "free", "br_fusion", "retry", "ground_return"):
        if not [x for x in rec if x["phase"] == name]:
            print(f"[sim] 缺少阶段 {name} 的数据")
            ok_global = False

    if fails:
        print("[sim] 未通过：")
        for x in fails:
            print("  - " + x)
        return 1
    if not ok_global:
        return 1
    print("[sim] 全部指标通过")
    return 0


if __name__ == "__main__":
    sys.exit(main())
