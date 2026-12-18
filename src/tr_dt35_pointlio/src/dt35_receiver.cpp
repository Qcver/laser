// dt35_receiver.cpp
//
// 作用：接收主控（192.168.1.48）通过以太网 UDP 发来的 DT35 激光测距数据。
//
//   一个 UDP 包 = 8 个 DT35 的原始距离，单位【0.1 mm】（raw_unit_mm=0.1）。
//   本节点负责：收包 -> 解析 -> 无效标记过滤 -> 单位换算(0.1mm->m) -> 占位值过滤
//              -> 每路中值滤波 -> 过期/超量程置 NaN -> 以固定频率发布 std_msgs/Float32MultiArray。
//
// 输出话题：/dt35/ranges
//   data[0..7] : 8 路距离，单位【米】；无效/超时/超量程/占位值为 NaN
//   layout.dim[0]: label="dt35", size=8，与 data 顺序一一对应
//
// 无效值约定：
//   主控现在用固定值 -1 表示“该路无回波/未安装”（可配 invalid_mm）。
//   负数本来就会被有效范围 [min_valid_mm, max_valid_mm] 拒绝，这里再显式识别一次，
//   单独统计，便于判断“某一路是不是一直没回波”。
//   旧的 94 mm 占位值过滤仍保留（placeholder_mm），但默认关闭——新协议下 94 mm
//   可能是一个真实的近距离回波，不能再无条件丢掉。
//
// 关于包布局：
//   主控实测下发 ASCII 文本，每包形如 "94,544,94,94,94,94,94,94\r\n"（8 路，mm）。
//   默认 layout=auto：优先识别 ASCII CSV，其次按包长 + 数值合理性在
//   u16le / u16be / i32le / f32le 中选择，命中一次后锁定，并打印原始 hex。
//   也可以直接把 layout 写成 ascii/u16le/u16be/i32le/f32le 跳过自动探测。

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <deque>
#include <limits>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace
{
constexpr size_t kChannels = 8;
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

enum class Layout
{
  kAuto,
  kAscii,   // 主控实测格式："94,544,94,94,94,94,94,94\r\n"
  kU16Le,
  kU16Be,
  kI32Le,
  kF32Le,
};

const char * layoutName(Layout l)
{
  switch (l) {
    case Layout::kAscii: return "ascii";
    case Layout::kU16Le: return "u16le";
    case Layout::kU16Be: return "u16be";
    case Layout::kI32Le: return "i32le";
    case Layout::kF32Le: return "f32le";
    case Layout::kAuto: return "auto";
  }
  return "unknown";
}

size_t layoutElementSize(Layout l)
{
  return (l == Layout::kU16Le || l == Layout::kU16Be) ? 2U : 4U;
}

double median(std::deque<double> v)
{
  if (v.empty()) {
    return kNaN;
  }
  std::sort(v.begin(), v.end());
  const size_t n = v.size();
  return (n % 2 == 1) ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

std::string toHex(const uint8_t * data, size_t len)
{
  static const char * kDigits = "0123456789abcdef";
  std::string s;
  s.reserve(len * 3);
  for (size_t i = 0; i < len; ++i) {
    s.push_back(kDigits[data[i] >> 4]);
    s.push_back(kDigits[data[i] & 0x0F]);
    if (i + 1 < len) {
      s.push_back(' ');
    }
  }
  return s;
}

// 主控实际下发的是 ASCII 文本，例如 "94,544,94,94,94,94,94,94\r\n"
bool isAsciiCsv(const uint8_t * data, size_t len)
{
  if (len < 3) {
    return false;
  }
  for (size_t i = 0; i < len; ++i) {
    const unsigned char c = data[i];
    if (!(std::isdigit(c) || c == ',' || c == '.' || c == '-' || c == '+' || c == ' ' ||
      c == '\r' || c == '\n' || c == 'e' || c == 'E'))
    {
      return false;
    }
  }
  return true;
}

bool parseAsciiCsv(const uint8_t * data, size_t len, std::array<double, kChannels> & out)
{
  const std::string s(reinterpret_cast<const char *>(data), len);
  size_t pos = 0;
  size_t idx = 0;
  while (idx < kChannels) {
    const size_t comma = s.find(',', pos);
    std::string tok = s.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
    while (!tok.empty() && std::isspace(static_cast<unsigned char>(tok.front()))) {
      tok.erase(tok.begin());
    }
    while (!tok.empty() && std::isspace(static_cast<unsigned char>(tok.back()))) {
      tok.pop_back();
    }
    if (tok.empty()) {
      return false;
    }
    try {
      size_t used = 0;
      out[idx] = std::stod(tok, &used);
      if (used != tok.size()) {
        return false;
      }
    } catch (const std::exception &) {
      return false;
    }
    ++idx;
    if (comma == std::string::npos) {
      break;
    }
    pos = comma + 1;
  }
  return idx == kChannels;
}
}  // namespace

class Dt35Receiver : public rclcpp::Node
{
public:
  Dt35Receiver() : Node("dt35_receiver")
  {
    // ---------------- 参数 ----------------
    bind_address_ = this->declare_parameter<std::string>("bind_address", "0.0.0.0");
    udp_port_ = this->declare_parameter<int>("udp_port", 6000);
    expected_sender_ip_ = this->declare_parameter<std::string>("expected_sender_ip", "192.168.1.48");
    output_topic_ = this->declare_parameter<std::string>("output_topic", "/dt35/ranges");

    publish_rate_ = this->declare_parameter<double>("publish_rate", 100.0);
    filter_window_ = this->declare_parameter<int>("filter_window", 5);
    stale_timeout_ = this->declare_parameter<double>("stale_timeout", 0.5);

    // DT35 量程 5 cm~5 m；近端 5 cm 以内、远端 5 m 以外以及不可用数据，主控统一发 -1。
    min_valid_mm_ = this->declare_parameter<double>("min_valid_mm", 50.0);
    max_valid_mm_ = this->declare_parameter<double>("max_valid_mm", 5000.0);

    // 原始数据的最小单位 [mm]：主控现在按 0.1 mm 下发，1 个计数 = 0.1 mm。
    // 若协议改回 mm，把它设为 1.0。
    raw_unit_mm_ = this->declare_parameter<double>("raw_unit_mm", 0.1);

    // 主控的显式无效标记（原始单位）。默认 -1。
    // 注意：-1 本身就是有效哨兵值，所以“是否启用”用单独的开关，不能用 <0 判断。
    invalid_mm_ = this->declare_parameter<double>("invalid_mm", -1.0);
    invalid_tol_mm_ = this->declare_parameter<double>("invalid_tol_mm", 0.5);
    invalid_enable_ = this->declare_parameter<bool>("invalid_enable", true);

    // 旧协议的 94 mm 占位值。新协议改用 -1，默认关闭，避免误杀真实的 94 mm 回波。
    placeholder_mm_ = this->declare_parameter<double>("placeholder_mm", -1.0);
    placeholder_tol_mm_ = this->declare_parameter<double>("placeholder_tol_mm", 2.0);

    byte_offset_ = this->declare_parameter<int>("byte_offset", 0);
    layout_ = parseLayoutName(this->declare_parameter<std::string>("layout", "auto"));
    raw_dump_packets_ = this->declare_parameter<int>("raw_dump_packets", 10);

    if (publish_rate_ <= 0.0) {
      publish_rate_ = 20.0;
    }
    if (filter_window_ < 1) {
      filter_window_ = 1;
    }
    if (stale_timeout_ <= 0.0) {
      stale_timeout_ = 0.5;
    }
    if (byte_offset_ < 0) {
      byte_offset_ = 0;
    }
    if (raw_dump_packets_ < 0) {
      raw_dump_packets_ = 0;
    }
    if (raw_unit_mm_ <= 0.0) {
      raw_unit_mm_ = 0.1;
    }
    dump_remaining_ = raw_dump_packets_;

    // ---------------- UDP 套接字 ----------------
    openSocket();

    // ---------------- 发布 ----------------
    pub_ = this->create_publisher<std_msgs::msg::Float32MultiArray>(output_topic_, 10);
    auto period = std::chrono::duration<double>(1.0 / publish_rate_);
    timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(period),
      std::bind(&Dt35Receiver::publishOutput, this));

    receive_thread_ = std::thread(&Dt35Receiver::receiveLoop, this);

    RCLCPP_INFO(
      this->get_logger(),
      "DT35 UDP: listen %s:%d, sender=%s, layout=%s, offset=%d, publish=%.1f Hz -> %s",
      bind_address_.c_str(), udp_port_,
      expected_sender_ip_.empty() ? "any" : expected_sender_ip_.c_str(),
      layoutName(layout_), byte_offset_, publish_rate_, output_topic_.c_str());
    RCLCPP_INFO(
      this->get_logger(),
      "数据约定：每包 8 路，原始单位 %.3f mm/计数，输出 %zu 路(m，无效为 NaN)，中值窗口=%d，超时=%.2fs，有效范围=[%.0f, %.0f] mm",
      raw_unit_mm_, kChannels, filter_window_, stale_timeout_, min_valid_mm_, max_valid_mm_);
    if (invalid_mm_ >= 0.0) {
      RCLCPP_INFO(
        this->get_logger(), "无效标记过滤：%.1f ± %.1f mm 视为无回波（置 NaN）",
        invalid_mm_, invalid_tol_mm_);
    }
    if (placeholder_mm_ >= 0.0) {
      RCLCPP_INFO(
        this->get_logger(), "占位值过滤：%.1f ± %.1f mm 视为无回波（置 NaN）",
        placeholder_mm_, placeholder_tol_mm_);
    } else {
      RCLCPP_INFO(this->get_logger(), "旧版 94 mm 占位值过滤已关闭（placeholder_mm < 0）");
    }
  }

  ~Dt35Receiver() override
  {
    running_ = false;
    if (receive_thread_.joinable()) {
      receive_thread_.join();
    }
    if (sock_ >= 0) {
      ::close(sock_);
      sock_ = -1;
    }
  }

private:
  // ---------------- 套接字 ----------------
  void openSocket()
  {
    sock_ = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_ < 0) {
      RCLCPP_FATAL(this->get_logger(), "socket() failed: %s", std::strerror(errno));
      throw std::runtime_error("socket failed");
    }

    int reuse = 1;
    ::setsockopt(sock_, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    // 加大接收缓冲，避免 20~50 Hz 突发时丢包（内核可能限幅，失败不影响功能）
    int rcvbuf = 1 << 20;
    ::setsockopt(sock_, SOL_SOCKET, SO_RCVBUF, &rcvbuf, sizeof(rcvbuf));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(udp_port_));
    if (bind_address_.empty() || bind_address_ == "0.0.0.0") {
      addr.sin_addr.s_addr = htonl(INADDR_ANY);
    } else if (::inet_pton(AF_INET, bind_address_.c_str(), &addr.sin_addr) != 1) {
      RCLCPP_FATAL(this->get_logger(), "invalid bind_address: %s", bind_address_.c_str());
      throw std::runtime_error("invalid bind address");
    }

    if (::bind(sock_, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
      RCLCPP_FATAL(
        this->get_logger(), "bind %s:%d failed: %s (端口被占用或无权限)",
        bind_address_.c_str(), udp_port_, std::strerror(errno));
      ::close(sock_);
      sock_ = -1;
      throw std::runtime_error("bind failed");
    }
  }

  void receiveLoop()
  {
    struct pollfd pfd;
    pfd.fd = sock_;
    pfd.events = POLLIN;
    pfd.revents = 0;

    std::array<uint8_t, 2048> buf{};
    while (rclcpp::ok() && running_) {
      const int rc = ::poll(&pfd, 1, 100);
      if (rc <= 0) {
        continue;
      }
      sockaddr_in from{};
      socklen_t from_len = sizeof(from);
      const ssize_t n = ::recvfrom(
        sock_, buf.data(), buf.size(), 0,
        reinterpret_cast<sockaddr *>(&from), &from_len);
      if (n <= 0) {
        continue;
      }
      handlePacket(buf.data(), static_cast<size_t>(n), from);
    }
  }

  // ---------------- 收包处理 ----------------
  void handlePacket(const uint8_t * data, size_t len, const sockaddr_in & from)
  {
    char sender[INET_ADDRSTRLEN] = {0};
    ::inet_ntop(AF_INET, &from.sin_addr, sender, sizeof(sender));

    if (!expected_sender_ip_.empty() && expected_sender_ip_ != sender) {
      dropped_sender_.fetch_add(1);
      return;
    }
    packets_.fetch_add(1);

    std::lock_guard<std::mutex> lock(mutex_);

    if (dump_remaining_ > 0) {
      --dump_remaining_;
      RCLCPP_INFO(
        this->get_logger(), "RX[%zu B] from %s:%u : %s",
        len, sender, ntohs(from.sin_port), toHex(data, len).c_str());
    }

    if (len != last_len_) {
      if (last_len_ != 0) {
        RCLCPP_INFO(this->get_logger(), "包长度变化: %zu -> %zu B", last_len_, len);
      }
      last_len_ = len;
    }

    if (!resolved_) {
      resolveLayout(data, len);
      if (!resolved_) {
        parse_fail_.fetch_add(1);
        return;
      }
    }

    std::array<double, kChannels> mm{};
    if (layout_ == Layout::kAscii) {
      if (!parseAsciiCsv(data, len, mm)) {
        parse_fail_.fetch_add(1);
        return;
      }
    } else {
      const size_t elem = layoutElementSize(layout_);
      if (len < elem * kChannels) {
        parse_fail_.fetch_add(1);
        return;
      }
      const size_t payload_off =
        (len >= byte_offset_ + elem * kChannels) ? static_cast<size_t>(byte_offset_)
                                                  : len - elem * kChannels;
      for (size_t i = 0; i < kChannels; ++i) {
        const uint8_t * p = data + payload_off + i * elem;
        double v = kNaN;
        if (layout_ == Layout::kU16Le) {
          v = static_cast<double>(static_cast<uint16_t>(p[0] | (p[1] << 8)));
        } else if (layout_ == Layout::kU16Be) {
          v = static_cast<double>(static_cast<uint16_t>((p[0] << 8) | p[1]));
        } else if (layout_ == Layout::kI32Le) {
          const uint32_t raw = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
            (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
          v = static_cast<double>(static_cast<int32_t>(raw));
        } else if (layout_ == Layout::kF32Le) {
          const uint32_t raw = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
            (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
          float f = 0.0F;
          std::memcpy(&f, &raw, sizeof(f));
          v = static_cast<double>(f);
        }
        mm[i] = v;
      }
    }

    for (size_t i = 0; i < kChannels; ++i) {
      if (isInvalidSentinel(mm[i])) {
        // 主控用 -1 表示“该路无回波/未安装”（此时还没缩放）
        sentinel_hits_.fetch_add(1);
        mm[i] = kNaN;
        continue;
      }
      mm[i] *= raw_unit_mm_;  // 原始计数 -> mm
      if (!validMm(mm[i])) {
        mm[i] = kNaN;
      } else if (isPlaceholder(mm[i])) {
        // 旧协议用固定值表示“无回波”，必须丢掉，否则会污染 DT35 解算
        placeholder_hits_[i].fetch_add(1);
        mm[i] = kNaN;
      }
    }

    for (size_t i = 0; i < kChannels; ++i) {
      if (std::isnan(mm[i])) {
        invalid_.fetch_add(1);
        // 超量程/断线：保留历史窗口只会让中值滞后，这里清空该路
        windows_[i].clear();
        continue;
      }
      windows_[i].push_back(mm[i]);
      while (static_cast<int>(windows_[i].size()) > filter_window_) {
        windows_[i].pop_front();
      }
    }

    last_rx_time_ = this->now();
    has_data_ = true;
  }

  // 依据包长 + 数值合理性选择布局，命中后锁定
  void resolveLayout(const uint8_t * data, size_t len)
  {
    if (layout_ != Layout::kAuto) {
      resolved_ = true;
      logLayout();
      return;
    }

    // ASCII CSV 优先：主控实测每包形如 "94,544,94,94,94,94,94,94\r\n"
    if (isAsciiCsv(data, len)) {
      std::array<double, kChannels> probe{};
      if (parseAsciiCsv(data, len, probe)) {
        layout_ = Layout::kAscii;
        resolved_ = true;
        logLayout();
        return;
      }
    }

    struct Candidate
    {
      Layout layout;
      size_t elem;
    };
    std::vector<Candidate> candidates = {
      {Layout::kU16Le, 2}, {Layout::kU16Be, 2}, {Layout::kI32Le, 4}, {Layout::kF32Le, 4}};

    Layout best = Layout::kAuto;
    int best_score = -1;
    size_t best_off = 0;
    for (const auto & c : candidates) {
      const size_t need = c.elem * kChannels;
      if (len < need) {
        continue;
      }
      // 优先“包头 + 载荷”的显式偏移；否则允许载荷贴在包尾（兼容未登记包头）
      std::vector<size_t> offsets;
      if (len == static_cast<size_t>(byte_offset_) + need) {
        offsets.push_back(static_cast<size_t>(byte_offset_));
      } else {
        offsets.push_back(static_cast<size_t>(byte_offset_));
        offsets.push_back(len - need);
      }
      for (size_t off : offsets) {
        const int score = scoreCandidate(data + off, c.layout);
        if (score > best_score) {
          best_score = score;
          best = c.layout;
          best_off = off;
        }
      }
    }

    // 8 路里至少 6 路落在合理区间才认为布局正确
    if (best != Layout::kAuto && best_score >= 6) {
      layout_ = best;
      byte_offset_ = static_cast<int>(best_off);
      resolved_ = true;
      logLayout();
    }
  }

  int scoreCandidate(const uint8_t * p, Layout layout) const
  {
    const size_t elem = layoutElementSize(layout);
    int score = 0;
    for (size_t i = 0; i < kChannels; ++i) {
      const uint8_t * q = p + i * elem;
      double v = kNaN;
      if (layout == Layout::kU16Le) {
        v = static_cast<double>(static_cast<uint16_t>(q[0] | (q[1] << 8)));
      } else if (layout == Layout::kU16Be) {
        v = static_cast<double>(static_cast<uint16_t>((q[0] << 8) | q[1]));
      } else if (layout == Layout::kI32Le) {
        const uint32_t raw = static_cast<uint32_t>(q[0]) | (static_cast<uint32_t>(q[1]) << 8) |
          (static_cast<uint32_t>(q[2]) << 16) | (static_cast<uint32_t>(q[3]) << 24);
        v = static_cast<double>(static_cast<int32_t>(raw));
      } else if (layout == Layout::kF32Le) {
        const uint32_t raw = static_cast<uint32_t>(q[0]) | (static_cast<uint32_t>(q[1]) << 8) |
          (static_cast<uint32_t>(q[2]) << 16) | (static_cast<uint32_t>(q[3]) << 24);
        float f = 0.0F;
        std::memcpy(&f, &raw, sizeof(f));
        v = static_cast<double>(f);
      }
      if ((v > 0.0 && v * raw_unit_mm_ <= 40000.0) || isInvalidSentinel(v)) {
        ++score;
      }
    }
    return score;
  }

  void logLayout()
  {
    RCLCPP_INFO(
      this->get_logger(), "解析布局已确定: layout=%s, byte_offset=%d",
      layoutName(layout_), byte_offset_);
  }

  bool validMm(double v) const
  {
    return std::isfinite(v) && v >= min_valid_mm_ && v <= max_valid_mm_;
  }

  bool isInvalidSentinel(double v) const
  {
    if (!invalid_enable_) {
      return false;
    }
    return std::fabs(v - invalid_mm_) <= invalid_tol_mm_;
  }

  bool isPlaceholder(double v) const
  {
    if (placeholder_mm_ < 0.0) {
      return false;
    }
    return std::fabs(v - placeholder_mm_) <= placeholder_tol_mm_;
  }

  // ---------------- 发布 ----------------
  void publishOutput()
  {
    if (!has_data_) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "等待 UDP 数据 %s:%d ...", bind_address_.c_str(), udp_port_);
      return;
    }

    std_msgs::msg::Float32MultiArray out;
    out.layout.dim.resize(1);
    out.layout.dim[0].label = "dt35";
    out.layout.dim[0].size = static_cast<uint32_t>(kChannels);
    out.layout.dim[0].stride = static_cast<uint32_t>(kChannels);
    out.layout.data_offset = 0;
    out.data.resize(kChannels, std::numeric_limits<float>::quiet_NaN());

    {
      std::lock_guard<std::mutex> lock(mutex_);
      const bool stale = !last_rx_time_.has_value() ||
        (this->now() - *last_rx_time_).seconds() > stale_timeout_;
      for (size_t i = 0; i < kChannels; ++i) {
        if (stale || windows_[i].empty()) {
          continue;  // 保持 NaN
        }
        const double m = median(windows_[i]) / 1000.0;
        out.data[i] = static_cast<float>(m);
      }
    }

    pub_->publish(out);
    logStats();
  }

  void logStats()
  {
    const auto now = std::chrono::steady_clock::now();
    if (last_stats_time_.time_since_epoch().count() == 0) {
      last_stats_time_ = now;
      return;
    }
    const double dt = std::chrono::duration<double>(now - last_stats_time_).count();
    if (dt < 2.0) {
      return;
    }
    const uint64_t pkts = packets_.exchange(0);
    const uint64_t bad_sender = dropped_sender_.exchange(0);
    const uint64_t bad_parse = parse_fail_.exchange(0);
    const uint64_t invalid = invalid_.exchange(0);
    const uint64_t sentinel = sentinel_hits_.exchange(0);

    std::string ph;
    for (size_t i = 0; i < kChannels; ++i) {
      ph += std::to_string(placeholder_hits_[i].exchange(0));
      ph += (i + 1 == kChannels) ? "" : "/";
    }

    last_stats_time_ = now;

    RCLCPP_INFO(
      this->get_logger(), "统计: %.1f pkt/s, 解析失败=%lu, 非预期源=%lu, 无效标记=%lu, 无效值=%lu, 占位值[0..7]=%s",
      pkts / dt, static_cast<unsigned long>(bad_parse),
      static_cast<unsigned long>(bad_sender), static_cast<unsigned long>(sentinel),
      static_cast<unsigned long>(invalid), ph.c_str());
  }

  static Layout parseLayoutName(const std::string & name)
  {
    if (name == "ascii") {
      return Layout::kAscii;
    }
    if (name == "u16le") {
      return Layout::kU16Le;
    }
    if (name == "u16be") {
      return Layout::kU16Be;
    }
    if (name == "i32le") {
      return Layout::kI32Le;
    }
    if (name == "f32le") {
      return Layout::kF32Le;
    }
    return Layout::kAuto;
  }

  // ---- 网络参数 ----
  std::string bind_address_;
  int udp_port_;
  std::string expected_sender_ip_;
  std::string output_topic_;
  double publish_rate_;
  int filter_window_;
  double stale_timeout_;
  double min_valid_mm_;
  double max_valid_mm_;
  double raw_unit_mm_;
  double invalid_mm_;
  double invalid_tol_mm_;
  bool invalid_enable_;
  double placeholder_mm_;
  double placeholder_tol_mm_;
  int byte_offset_;
  Layout layout_;
  int raw_dump_packets_;

  // ---- 套接字 ----
  int sock_ = -1;
  std::atomic<bool> running_{true};
  std::thread receive_thread_;

  // ---- 解析 / 数据 ----
  std::mutex mutex_;
  bool resolved_ = false;
  std::atomic<bool> has_data_{false};
  size_t last_len_ = 0;
  int dump_remaining_;
  std::array<std::deque<double>, kChannels> windows_;
  std::optional<rclcpp::Time> last_rx_time_;

  // ---- 统计 ----
  std::atomic<uint64_t> packets_{0};
  std::atomic<uint64_t> dropped_sender_{0};
  std::atomic<uint64_t> parse_fail_{0};
  std::atomic<uint64_t> invalid_{0};
  std::atomic<uint64_t> sentinel_hits_{0};
  std::array<std::atomic<uint64_t>, kChannels> placeholder_hits_{};
  std::chrono::steady_clock::time_point last_stats_time_{};

  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  try {
    rclcpp::spin(std::make_shared<Dt35Receiver>());
  } catch (const std::exception & e) {
    RCLCPP_ERROR(rclcpp::get_logger("dt35_receiver"), "启动失败: %s", e.what());
  }
  rclcpp::shutdown();
  return 0;
}
