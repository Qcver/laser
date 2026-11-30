// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_H_
#define TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_H_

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
// Member 'region'
// Member 'trigger'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/CalibStatus in the package tr_dt35_pointlio.
/**
  * 纠偏状态与校准前后位姿
 */
typedef struct tr_dt35_pointlio__msg__CalibStatus
{
  std_msgs__msg__Header header;
  /// 是否已经完成过至少一次硬校准
  bool calibrated;
  /// 当前是否处于纠偏事件中（区域 + 速度 + DT35 有效）
  bool event_active;
  /// 当前功能区
  rosidl_runtime_c__String region;
  /// 本次触发的区域名（无事件时为空）
  rosidl_runtime_c__String trigger;
  bool dt35_valid;
  float dt35_x;
  float dt35_y;
  float dt35_yaw_deg;
  float dt35_rms;
  int32_t dt35_inliers;
  /// 校准前（上一帧实际发布出去的位姿）；校准生效后的下一帧，这里就等于校准结果
  /// yaw 为场地航向 ψ（0°=车头朝 +x）
  float before_x;
  float before_y;
  float before_z;
  float before_roll_deg;
  float before_pitch_deg;
  float before_yaw_deg;
  /// 校准后（最终输出）位姿；yaw 同样为场地航向 ψ
  float after_x;
  float after_y;
  float after_z;
  float after_roll_deg;
  float after_pitch_deg;
  float after_yaw_deg;
  /// 输出相对“未纠偏雷达位姿”的累计修正量（不是相邻两帧的差）
  float offset_x;
  float offset_y;
  float offset_yaw_deg;
} tr_dt35_pointlio__msg__CalibStatus;

// Struct for a sequence of tr_dt35_pointlio__msg__CalibStatus.
typedef struct tr_dt35_pointlio__msg__CalibStatus__Sequence
{
  tr_dt35_pointlio__msg__CalibStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} tr_dt35_pointlio__msg__CalibStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_H_
