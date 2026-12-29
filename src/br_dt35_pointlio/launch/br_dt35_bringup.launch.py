"""
br_dt35_pointlio 总启动文件

一次拉起 BR 的“雷达 + 8 路 DT35”综合定位链

    br_dt35_pointlio/chassis_odom_global  雷达位姿 -> 场地系底盘位姿 -> /global/chassis_odom
    br_dt35_pointlio/dt35_receiver        UDP 8 路测距 -> /dt35/ranges
    br_dt35_pointlio/dt35_solver          射线匹配解算 -> /dt35/pose
    br_dt35_pointlio/laser_ctrl           纠偏决策 + 输出 -> /global/chassis_odom, /tr/calib_status, TF map->base_link

注意：
  · map 就是场地系：原点=场地中心，+x 向上（北），+y 向左（西），+z 向上。
  · 不复用 lio_naver 的 global_chassis_odom：那里 map 仍是 Point-LIO 世界系。
  · 只由 laser_ctrl 发布 TF map->base_link，chassis_odom_global 的 publish_tf 默认关闭。
  · 雷达驱动与 Point-LIO 默认不在这里启动（避免与已运行实例冲突）。
  · 所有可调参数都写在下面 CONFIG 区，改完直接 ros2 launch，不需要命令行传参。

用法：
    ros2 launch br_dt35_pointlio br_dt35_bringup.launch.py
"""

import os

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

# ==============================================================================
# CONFIG（按实测修改）

# 队伍颜色：red / blue。决定 field_layout.yaml 里的功能区是否按 y 镜像。
TEAM_COLOR = "blue"

# 开机瞬间【底盘中心】在场地系中的位姿。
# +x 向上（北），+y 向左（西）；航向 ψ=0° 表示车头朝 +x，逆时针为正。
#
# 启动区实测（规则书图 3）：每个半场在靠南围栏（x=-5.5）处有两个 700x700 方块，
# 中间留 100 间隙，合计 1500x700，贴着侧围栏那一角。
#   · 红队（+y，左半场）：x∈[-5.5,-4.8]，y∈[+4.8,+5.5]；内侧方块中心 (-5.15, +4.35)
#   · 蓝队（-y，右半场）：x∈[-5.5,-4.8]，y∈[-5.5,-4.8]；内侧方块中心 (-5.15, -4.35)
# br 默认停在【内侧】方块（离侧围栏 0.8 m，靠近场地中心）；贴围栏那个把 y 加/减 0.8。
# 注意：BR 的重试区不是这个格子，而是 L1 上的 700x700 区，见 field_layout.yaml 的 retry_zone/retry_centers。
START_CENTER = {
    "red": (-5.15, 4.35),
    "blue": (-5.15, -4.35),
}

INITIAL_X, INITIAL_Y = START_CENTER[TEAM_COLOR]
# 底盘中心离地高度 [m]。BR 从地面启动，这里保持 0.11；
# 上 L1 后雷达 z 会变成约 0.71，上 L2 约 1.01（field_layout 用这些高度区分同名 x/y 区域）。
# 高度过滤按绝对高度判墙：0.035 m 低于 80 mm 围栏和 50 mm 中央隔板，两者都能看见。
INITIAL_Z = 0.11
INITIAL_ROLL_DEG = 0.0
INITIAL_PITCH_DEG = 0.0
INITIAL_YAW_DEG = 0.0     # 车头朝 +x（北）

# 8 路 DT35 安装参数：每项 "x,y,z,yaw_deg,enabled"
#   底盘系：x 右 / y 前 / z 上；yaw 从底盘 +x 逆时针
#   下标 0-7：0 左上 -> 逆时针 -> 7 上右
# 底盘外形 500x500 mm（半宽 0.25 m）。槽位 4-7 为实测值，装在略外扩的支架上（最大 0.305 m）；
# 槽位 0-3 未实测，仍是旧占位值并保持 enabled=false，启用前必须实测替换。
DT35_SPECS = [
    "-0.25,0.35,0.05,90,false",    # 0 上边左（前左）
    "-0.35,0.25,0.05,180,false",   # 1 左边上
    "-0.35,-0.25,0.05,180,false",  # 2 左边下
    "-0.25,-0.35,0.05,-90,false",  # 3 下边左（后左）
    "0.21085,-0.305,-0.075,-90,true",    # 4 下边右（后右）
    "0.305,-0.21085,-0.075,0,true",      # 5 右边下
    "0.305,0.21085,-0.075,0,true",       # 6 右边上
    "0.21085,0.305,-0.075,90,true",      # 7 上边右（前右）
]

# UDP 下标 -> 安装槽位。主控下包顺序与上面的槽位不同时只改这里。
DT35_INDEX_MAP = [0, 1, 2, 3, 4, 5, 6, 7]

DT35_UDP_PORT = 6000
DT35_SENDER_IP = "192.168.1.48"   # 置空字符串表示不校验来源
DT35_RAW_UNIT_MM = 0.1            # 原始计数单位：0.1 mm/计数（协议改回 mm 时设 1.0）
DT35_INVALID_MM = -1.0            # 主控的无效标记（无回波/未安装）；<0 关闭
DT35_INVALID_TOL_MM = 0.5
DT35_PLACEHOLDER_MM = -1.0        # 旧版 94 mm 占位值过滤；新协议默认关闭（<0）
DT35_PLACEHOLDER_TOL_MM = 2.0

# 雷达驱动 / Point-LIO 是否一并启动
START_LIVOX = False
START_POINT_LIO = False
POINT_LIO_LAUNCH = os.path.expanduser(
    "~/point_lio/install/point_lio/share/point_lio/launch/mapping_mid360.launch.py")

PUBLISH_TF = True     # laser_ctrl 发布纠偏后的 map->base_link
DEBUG_LOG = True      # dt35_solver 1 Hz 打印每路实测/预测距离

# 场地布局配置文件
FIELD_CONFIG = PathJoinSubstitution([
    FindPackageShare("br_dt35_pointlio"), "config", "field_layout.yaml",
])

# ==============================================================================


def generate_launch_description():
    # ---------------- 雷达位姿 -> 场地系底盘位姿 ----------------
    chassis_odom_node = Node(
        package="br_dt35_pointlio",
        executable="chassis_odom_global",
        name="chassis_odom_global",
        output="screen",
        parameters=[{
            "input_odom_topic": "/aft_mapped_to_init",
            "output_odom_topic": "/radar/chassis_odom_raw",
            "map_frame_id": "map",
            "base_frame_id": "base_link",
            "camera_init_frame_id": "camera_init",
            "publish_rate": 50.0,

            # 开机位姿（场地系）
            "initial_x": INITIAL_X,
            "initial_y": INITIAL_Y,
            "initial_z": INITIAL_Z,
            "initial_roll_deg": INITIAL_ROLL_DEG,
            "initial_pitch_deg": INITIAL_PITCH_DEG,
            "initial_yaw_deg": INITIAL_YAW_DEG,

            # 雷达安装外参（沿用 lio_naver 的标定值，换车要重标）
            "mount_roll_deg": 0.0,
            "mount_pitch_deg": 0.0,
            "mount_yaw_deg": 91.3,
            "lidar_x": 0.19457,
            "lidar_y": 0.077,
            "lidar_z": 0.047,
            "trim_x": -0.011,
            "trim_y": -0.02329,
            "trim_z": 0.04412,

            "anchor_on_start": True,
            "anchor_samples": 10,
            "publish_tf": False,                    # 由 laser_ctrl 统一发布
            "publish_map_to_camera_init_tf": True,

            # 开机/重试时 DT35 解出的位姿从这里进来，覆盖上面的 initial_*
            "reanchor_topic": "/tr/reanchor",

            # DT35 反馈链路：/dt35/pose_map -> camera_init 系 body 位姿 /dt35/pose_for_lio
            "dt35_map_pose_topic": "/dt35/pose_map",
            "dt35_feedback_topic": "/dt35/pose_for_lio",
            "enable_dt35_feedback": True,
        }],
    )

    # ---------------- DT35 UDP 接收 ----------------
    dt35_receiver_node = Node(
        package="br_dt35_pointlio",
        executable="dt35_receiver",
        name="dt35_receiver",
        output="screen",
        parameters=[{
            "udp_port": DT35_UDP_PORT,
            "expected_sender_ip": DT35_SENDER_IP,
            "output_topic": "/dt35/ranges",
            "publish_rate": 200.0,         # 200 Hz 发布（UDP 300+ Hz 到达，中值窗取最近 5 包）
            "filter_window": 5,
            "stale_timeout": 0.5,
            "min_valid_mm": 50.0,
            "max_valid_mm": 5000.0,
            "raw_unit_mm": DT35_RAW_UNIT_MM,
            "invalid_mm": DT35_INVALID_MM,
            "invalid_tol_mm": DT35_INVALID_TOL_MM,
            "placeholder_mm": DT35_PLACEHOLDER_MM,
            "placeholder_tol_mm": DT35_PLACEHOLDER_TOL_MM,
            "raw_dump_packets": 10,
        }],
    )

    # ---------------- DT35 位姿解算 ----------------
    dt35_solver_node = Node(
        package="br_dt35_pointlio",
        executable="dt35_solver",
        name="dt35_solver",
        output="screen",
        parameters=[{
            "dt35_specs": DT35_SPECS,
            "dt35_index_map": DT35_INDEX_MAP,
            "field_config": FIELD_CONFIG,
            "team_color": TEAM_COLOR,
            "initial_x": INITIAL_X,
            "initial_y": INITIAL_Y,
            "publish_rate": 200.0,
            # L1 重试区只有两面墙可被 5/6/7 看到；允许 2 路退化为
            # 2 自由度解（yaw 固定为雷达值），否则 inliers<3 会一直 invalid。
            "min_inliers": 2,
            "debug_log": DEBUG_LOG,
            # 反馈模式：雷达先验只作初值/信任域，不再加入代价；fuse 区发布标准位姿
            "use_radar_prior_in_cost": False,
            "publish_feedback_pose": True,
            "feedback_regions": ["br_fusion"],
        }],
    )

    # ---------------- 纠偏决策 / 最终输出 ----------------
    laser_ctrl_node = Node(
        package="br_dt35_pointlio",
        executable="laser_ctrl",
        name="laser_ctrl",
        output="screen",
        parameters=[{
            "field_config": FIELD_CONFIG,
            "team_color": TEAM_COLOR,
            "initial_x": INITIAL_X,
            "initial_y": INITIAL_Y,
            "radar_odom_topic": "/radar/chassis_odom_raw",
            "output_pose_topic": "/global/chassis_odom",
            "publish_rate": 10.0,          # 对外位姿 + TF 10 Hz（源数据本身 10 Hz）
            "output_filter_window": 5,     # 对外输出滑动均值窗口 n=5
            "dt35_rate_hz": 200.0,          # /dt35/pose 期望频率（仅用于日志换算确认时长）
            "start_confirm_frames": 200,   # 开机取 200 帧（200 Hz 下 1 s）均值
            "confirm_frames": 200,         # 重试取 200 帧（200 Hz 下 1 s）均值
            "reanchor_topic": "/tr/reanchor",
            "reanchor_timeout": 0.3,
            "publish_tf": PUBLISH_TF,
            # fuse 区纠偏交给 Point-LIO iEKF，本地不再修改 C_
            "lio_feedback_enabled": True,
        }],
    )

    actions = [
        chassis_odom_node,
        dt35_receiver_node,
        dt35_solver_node,
        laser_ctrl_node,
    ]

    # ---------------- 可选：雷达驱动 / Point-LIO ----------------
    if START_LIVOX:
        actions.append(
            IncludeLaunchDescription(
                PythonLaunchDescriptionSource([
                    FindPackageShare("livox_ros_driver2"),
                    "/launch_ROS2/msg_MID360_launch.py",
                ]),
            )
        )

    if START_POINT_LIO:
        actions.append(
            IncludeLaunchDescription(
                PythonLaunchDescriptionSource(POINT_LIO_LAUNCH),
                launch_arguments={"rviz": "false"}.items(),
            )
        )

    return LaunchDescription(actions)
