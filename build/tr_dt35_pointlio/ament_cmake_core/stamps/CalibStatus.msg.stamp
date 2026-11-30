# 纠偏状态与校准前后位姿
std_msgs/Header header

bool calibrated     # 是否已经完成过至少一次硬校准
bool event_active   # 当前是否处于纠偏事件中（区域 + 速度 + DT35 有效）
string region       # 当前功能区
string trigger      # 本次触发的区域名（无事件时为空）

bool dt35_valid
float32 dt35_x
float32 dt35_y
float32 dt35_yaw_deg
float32 dt35_rms
int32 dt35_inliers

# 校准前（上一帧实际发布出去的位姿）；校准生效后的下一帧，这里就等于校准结果
# yaw 为场地航向 ψ（0°=车头朝 +x）
float32 before_x
float32 before_y
float32 before_z
float32 before_roll_deg
float32 before_pitch_deg
float32 before_yaw_deg

# 校准后（最终输出）位姿；yaw 同样为场地航向 ψ
float32 after_x
float32 after_y
float32 after_z
float32 after_roll_deg
float32 after_pitch_deg
float32 after_yaw_deg

# 输出相对“未纠偏雷达位姿”的累计修正量（不是相邻两帧的差）
float32 offset_x
float32 offset_y
float32 offset_yaw_deg
