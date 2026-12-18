// field_model.hpp
//
// 场地几何与位姿工具的公共头文件，供 dt35_solver / laser_ctrl 共用。
//
// 坐标系约定（全文一致）：
//   场地系 F：原点 = 场地中心；+x 向上（北）；+y 向左（西）；+z 向上。
//   底盘系 C：x 右 / y 前 / z 上（与 lio_naver 的 base_link 一致）。
//   航向 ψ（本文件里的 yaw 一律指它）：0° 表示车头（底盘 +y）指向场地 +x，
//     逆时针为正（转向 +y 一侧）。
//   底盘 x 轴在场地系中的方位角 θ = ψ - 90°。现有 global_chassis_odom 输出的
//   RPY yaw 就是 θ，两者固定差 90°，务必不要混用。
//
// 平面位姿 Pose2D 只描述 x, y, ψ，用于纠偏；z/roll/pitch 永远来自雷达。

#ifndef TR_DT35_POINTLIO__FIELD_MODEL_HPP_
#define TR_DT35_POINTLIO__FIELD_MODEL_HPP_

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include <geometry_msgs/msg/quaternion.hpp>
#include <yaml-cpp/yaml.h>

namespace tr_dt35_pointlio
{

constexpr double kPi = 3.14159265358979323846;

inline double deg2rad(double d) {return d * kPi / 180.0;}
inline double rad2deg(double r) {return r * 180.0 / kPi;}

// 把角度归一到 [-pi, pi)
inline double wrapAngle(double a)
{
  return std::remainder(a, 2.0 * kPi);
}

// ---------------- 平面位姿 ----------------
struct Pose2D
{
  double x{0.0};
  double y{0.0};
  double yaw{0.0};
};

// P_out = a ∘ b
inline Pose2D compose(const Pose2D & a, const Pose2D & b)
{
  const double c = std::cos(a.yaw);
  const double s = std::sin(a.yaw);
  return Pose2D{
    a.x + c * b.x - s * b.y,
    a.y + s * b.x + c * b.y,
    wrapAngle(a.yaw + b.yaw)};
}

inline Pose2D inverse(const Pose2D & p)
{
  const double c = std::cos(p.yaw);
  const double s = std::sin(p.yaw);
  return Pose2D{-(c * p.x + s * p.y), s * p.x - c * p.y, wrapAngle(-p.yaw)};
}

// Δ = P_a ∘ P_b^-1 ：满足 P_a = Δ ∘ P_b 的刚性修正量
// （纠偏就用它：C = P_dt35 ∘ P_raw^-1，于是 C ∘ P_raw = P_dt35）
inline Pose2D relative(const Pose2D & a, const Pose2D & b)
{
  return compose(a, inverse(b));
}

// 点 p 在 pose 局部系中的坐标 -> 场地系坐标
inline double applyX(const Pose2D & pose, double px, double py)
{
  return pose.x + std::cos(pose.yaw) * px - std::sin(pose.yaw) * py;
}
inline double applyY(const Pose2D & pose, double px, double py)
{
  return pose.y + std::sin(pose.yaw) * px + std::cos(pose.yaw) * py;
}

// ---------------- 场地几何 ----------------
struct Point2
{
  double x{0.0};
  double y{0.0};
};

// 墙面：一条竖直的线段（俯视看），height 为离地高度
struct Segment
{
  double x1{0.0};
  double y1{0.0};
  double x2{0.0};
  double y2{0.0};
  double height{0.0};
};

// 圆柱（俯视看是个圆），height 为离地高度
struct Circle
{
  double cx{0.0};
  double cy{0.0};
  double r{0.0};
  double height{0.0};
};

struct Region
{
  std::string name;
  std::vector<Point2> polygon;
  double speed_max{0.2};
  std::string mode{"fuse"};  // override / fuse
  int confirm_frames{0};      // >0 时覆盖全局 confirm_frames（融合区用 25，重试区用 100）
  // 该功能区允许的底盘中心高度范围 [m]（场地系 z，不是 DT35 传感器高度）。
  // 默认不限制；用于把同一 x/y 的地面区和 L1/L2 区分开。
  double z_min{-std::numeric_limits<double>::infinity()};
  double z_max{std::numeric_limits<double>::infinity()};
};

struct FieldConfig
{
  double half_extent{5.5};
  double divider_margin{0.05};
  double region_margin{0.0};

  std::vector<Segment> walls;
  std::vector<Circle> circles;
  std::vector<Region> regions;  // 已按队伍做过 y 镜像

  double start_half_size{0.8};
  double start_speed_max{0.05};
  double start_z_min{-std::numeric_limits<double>::infinity()};
  double start_z_max{std::numeric_limits<double>::infinity()};

  double retry_half_size{0.7};
  double retry_speed_max{0.2};
  double retry_yaw_max_deg{5.0};
  double retry_z_min{-std::numeric_limits<double>::infinity()};
  double retry_z_max{std::numeric_limits<double>::infinity()};
  bool retry_at_start{true};   // false：开机格不再兼作重试区，只用 retry_centers

  std::vector<Point2> retry_centers;
};

// ---------------- 几何运算 ----------------
// 射线 (ox,oy) + t*(dx,dy) 与线段求交，返回最近的 t > 0
inline bool raySegment(
  double ox, double oy, double dx, double dy,
  const Segment & s, double & t_out)
{
  const double rx = s.x2 - s.x1;
  const double ry = s.y2 - s.y1;
  const double den = dx * ry - dy * rx;
  if (std::fabs(den) < 1e-9) {
    return false;
  }
  const double wx = s.x1 - ox;
  const double wy = s.y1 - oy;
  const double t = (wx * ry - wy * rx) / den;
  const double u = (wx * dy - wy * dx) / den;
  if (t <= 1e-6 || u < -1e-9 || u > 1.0 + 1e-9) {
    return false;
  }
  t_out = t;
  return true;
}

// 射线与圆求交，取最近的正根
inline bool rayCircle(
  double ox, double oy, double dx, double dy,
  const Circle & c, double & t_out)
{
  const double fx = ox - c.cx;
  const double fy = oy - c.cy;
  const double b = 2.0 * (dx * fx + dy * fy);
  const double cc = fx * fx + fy * fy - c.r * c.r;
  const double disc = b * b - 4.0 * cc;  // a = 1（方向为单位向量）
  if (disc < 0.0) {
    return false;
  }
  const double sq = std::sqrt(disc);
  const double t1 = 0.5 * (-b - sq);
  const double t2 = 0.5 * (-b + sq);
  if (t1 > 1e-6) {
    t_out = t1;
    return true;
  }
  if (t2 > 1e-6) {
    t_out = t2;
    return true;
  }
  return false;
}

inline bool pointInPolygon(const std::vector<Point2> & poly, double x, double y)
{
  bool inside = false;
  const size_t n = poly.size();
  if (n < 3) {
    return false;
  }
  for (size_t i = 0, j = n - 1; i < n; j = i++) {
    const double yi = poly[i].y;
    const double yj = poly[j].y;
    if ((yi > y) != (yj > y)) {
      const double xi = poly[i].x;
      const double xj = poly[j].x;
      const double x_cross = (xj - xi) * (y - yi) / (yj - yi) + xi;
      if (x < x_cross) {
        inside = !inside;
      }
    }
  }
  return inside;
}

inline double distPointSegment(
  double px, double py,
  double x1, double y1, double x2, double y2)
{
  const double vx = x2 - x1;
  const double vy = y2 - y1;
  const double wx = px - x1;
  const double wy = py - y1;
  const double len2 = vx * vx + vy * vy;
  double t = 0.0;
  if (len2 > 1e-12) {
    t = std::clamp((wx * vx + wy * vy) / len2, 0.0, 1.0);
  }
  const double dx = px - (x1 + t * vx);
  const double dy = py - (y1 + t * vy);
  return std::hypot(dx, dy);
}

inline double distPointPolygon(const std::vector<Point2> & poly, double x, double y)
{
  double best = std::numeric_limits<double>::infinity();
  const size_t n = poly.size();
  for (size_t i = 0, j = n - 1; i < n; j = i++) {
    best = std::min(
      best, distPointSegment(x, y, poly[j].x, poly[j].y, poly[i].x, poly[i].y));
  }
  return best;
}

// 在多边形内部，或距边界 margin 以内
inline bool pointInRegion(
  const std::vector<Point2> & poly, double x, double y, double margin)
{
  if (pointInPolygon(poly, x, y)) {
    return true;
  }
  if (margin <= 0.0) {
    return false;
  }
  return distPointPolygon(poly, x, y) <= margin;
}

inline std::vector<Point2> mirrorPolygonY(const std::vector<Point2> & poly)
{
  std::vector<Point2> out(poly.size());
  for (size_t i = 0; i < poly.size(); ++i) {
    out[i] = Point2{poly[i].x, -poly[i].y};
  }
  return out;
}

// 以 (cx, cy) 为中心、半边长 half 的正方形（逆时针）
inline std::vector<Point2> makeSquare(double cx, double cy, double half)
{
  return {
    Point2{cx - half, cy - half},
    Point2{cx + half, cy - half},
    Point2{cx + half, cy + half},
    Point2{cx - half, cy + half}};
}

// 把 start / retry（绑定到初始位姿）+ YAML 里的功能区合成一个列表
inline std::vector<Region> buildRegions(
  const FieldConfig & cfg, double initial_x, double initial_y)
{
  std::vector<Region> out;

  Region start;
  start.name = "start";
  start.polygon = makeSquare(initial_x, initial_y, cfg.start_half_size);
  start.speed_max = cfg.start_speed_max;
  start.mode = "override";
  start.z_min = cfg.start_z_min;
  start.z_max = cfg.start_z_max;
  out.push_back(start);

  Region retry;
  retry.name = "retry";
  retry.polygon = makeSquare(initial_x, initial_y, cfg.retry_half_size);
  retry.speed_max = cfg.retry_speed_max;
  retry.mode = "override";
  retry.z_min = cfg.retry_z_min;
  retry.z_max = cfg.retry_z_max;
  if (cfg.retry_at_start) {
    out.push_back(retry);
  }

  for (const auto & c : cfg.retry_centers) {
    Region extra = retry;
    extra.polygon = makeSquare(c.x, c.y, cfg.retry_half_size);
    out.push_back(extra);
  }

  for (const auto & r : cfg.regions) {
    out.push_back(r);
  }
  return out;
}

// 返回命中的第一个区域名（按 buildRegions 的顺序，优先级即顺序）；无命中返回空串。
// z 为底盘中心在场地系中的高度，用来区分地面 / L1 / L2 的同名 x/y 区域。
inline std::string classifyRegion(
  const std::vector<Region> & regions, double x, double y, double z, double margin)
{
  for (const auto & r : regions) {
    if (z < r.z_min || z > r.z_max) {
      continue;
    }
    if (pointInRegion(r.polygon, x, y, margin)) {
      return r.name;
    }
  }
  return std::string();
}

// 是否存在名为 name 的区域包含 (x,y,z)；用于 retry 可能有多块（地面 + L1）的情况。
inline bool anyRegionContains(
  const std::vector<Region> & regions, const std::string & name,
  double x, double y, double z, double margin)
{
  for (const auto & r : regions) {
    if (r.name != name) {
      continue;
    }
    if (z < r.z_min || z > r.z_max) {
      continue;
    }
    if (pointInRegion(r.polygon, x, y, margin)) {
      return true;
    }
  }
  return false;
}

// ---------------- 四元数 / RPY ----------------
inline geometry_msgs::msg::Quaternion quaternionFromRPY(double roll, double pitch, double yaw)
{
  const double cr = std::cos(0.5 * roll);
  const double sr = std::sin(0.5 * roll);
  const double cp = std::cos(0.5 * pitch);
  const double sp = std::sin(0.5 * pitch);
  const double cy = std::cos(0.5 * yaw);
  const double sy = std::sin(0.5 * yaw);

  geometry_msgs::msg::Quaternion q;
  q.w = cr * cp * cy + sr * sp * sy;
  q.x = sr * cp * cy - cr * sp * sy;
  q.y = cr * sp * cy + sr * cp * sy;
  q.z = cr * cp * sy - sr * sp * cy;
  return q;
}

inline void rpyFromQuaternion(
  const geometry_msgs::msg::Quaternion & q, double & roll, double & pitch, double & yaw)
{
  const double x = q.x;
  const double y = q.y;
  const double z = q.z;
  const double w = q.w;
  const double sinr_cosp = 2.0 * (w * x + y * z);
  const double cosr_cosp = 1.0 - 2.0 * (x * x + y * y);
  roll = std::atan2(sinr_cosp, cosr_cosp);

  double sinp = 2.0 * (w * y - z * x);
  sinp = std::clamp(sinp, -1.0, 1.0);
  pitch = std::asin(sinp);

  const double siny_cosp = 2.0 * (w * z + x * y);
  const double cosy_cosp = 1.0 - 2.0 * (y * y + z * z);
  yaw = std::atan2(siny_cosp, cosy_cosp);
}

// 底盘系姿态四元数 -> 场地航向 ψ
inline double headingFromQuaternion(const geometry_msgs::msg::Quaternion & q)
{
  double r = 0.0;
  double p = 0.0;
  double y = 0.0;
  rpyFromQuaternion(q, r, p, y);
  return wrapAngle(y + 0.5 * kPi);
}

// 场地航向 ψ + 雷达的 roll/pitch -> 底盘系姿态四元数（θ = ψ - 90°）
inline geometry_msgs::msg::Quaternion quaternionFromHeading(
  double heading, double roll, double pitch)
{
  return quaternionFromRPY(roll, pitch, wrapAngle(heading - 0.5 * kPi));
}

// ---------------- 配置加载 ----------------
namespace detail
{
inline double asDouble(const YAML::Node & n, const std::string & what)
{
  if (!n) {
    throw std::runtime_error("field_layout.yaml 缺少字段: " + what);
  }
  try {
    return n.as<double>();
  } catch (const std::exception &) {
    throw std::runtime_error("field_layout.yaml 字段不是数字: " + what);
  }
}

inline std::vector<double> asDoubleList(const YAML::Node & n, size_t expect, const std::string & what)
{
  if (!n || !n.IsSequence() || n.size() != expect) {
    throw std::runtime_error(
      "field_layout.yaml 字段 " + what + " 需要 " + std::to_string(expect) + " 个数字");
  }
  std::vector<double> out;
  out.reserve(expect);
  for (const auto & v : n) {
    out.push_back(v.as<double>());
  }
  return out;
}
}  // namespace detail

inline FieldConfig loadFieldConfig(const std::string & path, bool mirror_y)
{
  FieldConfig cfg;
  YAML::Node root;
  try {
    root = YAML::LoadFile(path);
  } catch (const std::exception & e) {
    throw std::runtime_error("读取场地配置失败 (" + path + "): " + e.what());
  }

  if (root["field"]) {
    const auto & f = root["field"];
    if (f["half_extent"]) {
      cfg.half_extent = detail::asDouble(f["half_extent"], "field.half_extent");
    }
    if (f["divider_margin"]) {
      cfg.divider_margin = detail::asDouble(f["divider_margin"], "field.divider_margin");
    }
    if (f["region_margin"]) {
      cfg.region_margin = detail::asDouble(f["region_margin"], "field.region_margin");
    }
  }

  if (root["start_zone"]) {
    const auto & z = root["start_zone"];
    if (z["half_size"]) {
      cfg.start_half_size = detail::asDouble(z["half_size"], "start_zone.half_size");
    }
    if (z["speed_max"]) {
      cfg.start_speed_max = detail::asDouble(z["speed_max"], "start_zone.speed_max");
    }
    if (z["z_min"]) {
      cfg.start_z_min = detail::asDouble(z["z_min"], "start_zone.z_min");
    }
    if (z["z_max"]) {
      cfg.start_z_max = detail::asDouble(z["z_max"], "start_zone.z_max");
    }
  }

  if (root["retry_zone"]) {
    const auto & z = root["retry_zone"];
    if (z["half_size"]) {
      cfg.retry_half_size = detail::asDouble(z["half_size"], "retry_zone.half_size");
    }
    if (z["speed_max"]) {
      cfg.retry_speed_max = detail::asDouble(z["speed_max"], "retry_zone.speed_max");
    }
    if (z["yaw_max_deg"]) {
      cfg.retry_yaw_max_deg = detail::asDouble(z["yaw_max_deg"], "retry_zone.yaw_max_deg");
    }
    if (z["z_min"]) {
      cfg.retry_z_min = detail::asDouble(z["z_min"], "retry_zone.z_min");
    }
    if (z["z_max"]) {
      cfg.retry_z_max = detail::asDouble(z["z_max"], "retry_zone.z_max");
    }
    if (z["at_start"]) {
      cfg.retry_at_start = z["at_start"].as<bool>();
    }
  }

  if (root["retry_centers"]) {
    for (const auto & item : root["retry_centers"]) {
      const auto v = detail::asDoubleList(item, 2, "retry_centers[]");
      cfg.retry_centers.push_back(Point2{v[0], mirror_y ? -v[1] : v[1]});
    }
  }

  // 墙面：场地系绝对坐标，红蓝两半都要显式写出，不做镜像
  if (root["walls"]) {
    for (const auto & item : root["walls"]) {
      const auto v = detail::asDoubleList(item, 5, "walls[]");
      cfg.walls.push_back(Segment{v[0], v[1], v[2], v[3], v[4]});
    }
  }

  if (root["circles"]) {
    for (const auto & item : root["circles"]) {
      const auto v = detail::asDoubleList(item, 4, "circles[]");
      cfg.circles.push_back(Circle{v[0], mirror_y ? -v[1] : v[1], v[2], v[3]});
    }
  }

  if (root["regions"]) {
    for (const auto & kv : root["regions"]) {
      const std::string name = kv.first.as<std::string>();
      const YAML::Node & body = kv.second;
      Region r;
      r.name = name;
      if (!body["polygon"] || !body["polygon"].IsSequence() || body["polygon"].size() < 3) {
        throw std::runtime_error("field_layout.yaml: regions." + name + ".polygon 至少需要 3 个点");
      }
      for (const auto & pt : body["polygon"]) {
        const auto v = detail::asDoubleList(pt, 2, "regions." + name + ".polygon[]");
        r.polygon.push_back(Point2{v[0], mirror_y ? -v[1] : v[1]});
      }
      if (body["speed_max"]) {
        r.speed_max = detail::asDouble(body["speed_max"], "regions." + name + ".speed_max");
      }
      if (body["z_min"]) {
        r.z_min = detail::asDouble(body["z_min"], "regions." + name + ".z_min");
      }
      if (body["z_max"]) {
        r.z_max = detail::asDouble(body["z_max"], "regions." + name + ".z_max");
      }
      if (body["confirm_frames"]) {
        r.confirm_frames = body["confirm_frames"].as<int>();
      }
      if (body["mode"]) {
        r.mode = body["mode"].as<std::string>();
      }
      cfg.regions.push_back(r);
    }
  }

  if (cfg.walls.empty()) {
    throw std::runtime_error("field_layout.yaml: walls 为空，DT35 解算无几何可用");
  }
  if (cfg.regions.empty()) {
    throw std::runtime_error("field_layout.yaml: regions 为空");
  }
  return cfg;
}

}  // namespace tr_dt35_pointlio

#endif  // TR_DT35_POINTLIO__FIELD_MODEL_HPP_
