# 底盘在场地系（map）中的位姿，laser_ctrl 对外的唯一输出。
# 位置单位 m；姿态为底盘系 RPY，单位度。
# yaw_deg 是 RPY 的 θ（底盘 x 轴的方位角），场地航向 ψ = yaw_deg + 90°。
std_msgs/Header header

float32 x
float32 y
float32 z
float32 roll_deg
float32 pitch_deg
float32 yaw_deg
