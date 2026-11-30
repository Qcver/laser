# DT35 解算出的底盘中心绝对位姿（场地系）
std_msgs/Header header

bool valid          # 解算是否通过验收
string reason       # valid=false 时的原因：stale/outside_zone/no_dt35/no_solution/rms/lambda/out_of_field/heading_dev
bool yaw_fixed      # true=本次只解出 x,y，yaw 沿用雷达先验（该区域航向几何上不可观测）
float64 x           # 底盘中心 x [m]，场地系（原点=场地中心，+x 向上/北，+y 向左/西）
float64 y           # 底盘中心 y [m]
float64 yaw_deg     # 车头航向 ψ [deg]：0°=车头朝 +x，逆时针为正
float64 rms         # 距离残差 RMS [m]
int32 inliers       # 内点路数
float64 lambda_min  # 距离残差信息矩阵 J^T J 的最小特征值（可观性）
string region       # 当前所处功能区：start/retry/pick_top/pick_pearl/pick_base/corridor
