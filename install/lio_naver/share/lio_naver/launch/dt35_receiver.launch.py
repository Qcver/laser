from launch import LaunchDescription
from launch_ros.actions import Node
"""
source install/setup.bash
ros2 launch lio_naver dt35_receiver.launch.py
ros2 topic echo /dt35/ranges
"""

def generate_launch_description():
    # ================= DT35 激光测距 UDP 接收 =================
    # 主控 192.168.1.48 -> 本机 UDP 6000，每包 8 路 DT35 距离（原始单位 0.1 mm，-1=无效）
    # 输出：/dt35/ranges（std_msgs/Float32MultiArray，8 路，单位 m，无效为 NaN）
    dt35_receiver_node = Node(
        package='lio_naver',
        executable='dt35_receiver',
        name='dt35_receiver',
        output='screen',
        parameters=[{
            # ---- 网络 ----
            'bind_address': '0.0.0.0',          # 本机有多个网口时绑 0.0.0.0 最稳
            'udp_port': 6000,
            'expected_sender_ip': '192.168.1.48',  # 置空字符串表示不校验来源

            # ---- 输出 ----
            'output_topic': '/dt35/ranges',
            'publish_rate': 20.0,               # 固定发布频率 [Hz]
            'filter_window': 5,                 # 每路中值滤波窗口（1 = 不滤波）
            'stale_timeout': 0.5,               # 超过该时间没收到新包 -> 全部置 NaN [s]

            # ---- 有效范围（按换算后的 mm 判断）：DT35 量程 5 cm~5 m ----
            'min_valid_mm': 50.0,
            'max_valid_mm': 5000.0,
            'raw_unit_mm': 0.1,                 # 原始计数单位：0.1 mm/计数（改回 mm 时设 1.0）
            'invalid_mm': -1.0,                 # 无回波/未安装的无效标记（原始单位）
            'invalid_tol_mm': 0.5,

            # ---- 包布局 ----
            # auto：自动识别 ASCII CSV（主控实测 "94,544,...\r\n"）和 u16le/u16be/i32le/f32le；
            # 已知布局时可直接写 ascii / u16le / u16be / i32le / f32le。
            'layout': 'auto',
            'byte_offset': 0,                   # 若包头固定长度，填包头字节数
            'raw_dump_packets': 10,             # 启动后打印前 N 个包的原始 hex
        }]
    )

    return LaunchDescription([
        dt35_receiver_node,
    ])
