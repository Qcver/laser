// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_H_
#define TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'reason'
// Member 'region'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/Dt35Pose in the package tr_dt35_pointlio.
/**
  * DT35 解算出的底盘中心绝对位姿（场地系）
 */
typedef struct tr_dt35_pointlio__msg__Dt35Pose
{
  std_msgs__msg__Header header;
  /// 解算是否通过验收
  bool valid;
  /// valid=false 时的原因：stale/outside_zone/no_dt35/no_solution/rms/lambda/out_of_field/heading_dev
  rosidl_runtime_c__String reason;
  /// true=本次只解出 x,y，yaw 沿用雷达先验（该区域航向几何上不可观测）
  bool yaw_fixed;
  /// 底盘中心 x，场地系（原点=场地中心，+x 向上/北，+y 向左/西）
  double x;
  /// 底盘中心 y
  double y;
  /// 车头航向 ψ：0°=车头朝 +x，逆时针为正
  double yaw_deg;
  /// 距离残差 RMS
  double rms;
  /// 内点路数
  int32_t inliers;
  /// 距离残差信息矩阵 J^T J 的最小特征值（可观性）
  double lambda_min;
  /// 当前所处功能区：start/retry/pick_top/pick_pearl/pick_base/corridor
  rosidl_runtime_c__String region;
} tr_dt35_pointlio__msg__Dt35Pose;

// Struct for a sequence of tr_dt35_pointlio__msg__Dt35Pose.
typedef struct tr_dt35_pointlio__msg__Dt35Pose__Sequence
{
  tr_dt35_pointlio__msg__Dt35Pose * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} tr_dt35_pointlio__msg__Dt35Pose__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_H_
