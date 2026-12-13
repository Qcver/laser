#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "tr_dt35_pointlio__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__Dt35Pose() -> *const std::ffi::c_void;
}

#[link(name = "tr_dt35_pointlio__rosidl_generator_c")]
extern "C" {
    fn tr_dt35_pointlio__msg__Dt35Pose__init(msg: *mut Dt35Pose) -> bool;
    fn tr_dt35_pointlio__msg__Dt35Pose__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Dt35Pose>, size: usize) -> bool;
    fn tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Dt35Pose>);
    fn tr_dt35_pointlio__msg__Dt35Pose__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Dt35Pose>, out_seq: *mut rosidl_runtime_rs::Sequence<Dt35Pose>) -> bool;
}

// Corresponds to tr_dt35_pointlio__msg__Dt35Pose
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// DT35 解算出的底盘中心绝对位姿（场地系）

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Dt35Pose {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// 解算是否通过验收
    pub valid: bool,

    /// valid=false 时的原因：stale/outside_zone/no_dt35/no_solution/rms/lambda/out_of_field/heading_dev
    pub reason: rosidl_runtime_rs::String,

    /// true=本次只解出 x,y，yaw 沿用雷达先验（该区域航向几何上不可观测）
    pub yaw_fixed: bool,

    /// 底盘中心 x，场地系（原点=场地中心，+x 向上/北，+y 向左/西）
    pub x: f64,

    /// 底盘中心 y
    pub y: f64,

    /// 车头航向 ψ：0°=车头朝 +x，逆时针为正
    pub yaw_deg: f64,

    /// 距离残差 RMS
    pub rms: f64,

    /// 内点路数
    pub inliers: i32,

    /// 距离残差信息矩阵 J^T J 的最小特征值（可观性）
    pub lambda_min: f64,

    /// 当前所处功能区：start/retry/pick_top
    pub region: rosidl_runtime_rs::String,

}



impl Default for Dt35Pose {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !tr_dt35_pointlio__msg__Dt35Pose__init(&mut msg as *mut _) {
        panic!("Call to tr_dt35_pointlio__msg__Dt35Pose__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Dt35Pose {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__Dt35Pose__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__Dt35Pose__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Dt35Pose {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Dt35Pose where Self: Sized {
  const TYPE_NAME: &'static str = "tr_dt35_pointlio/msg/Dt35Pose";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__Dt35Pose() }
  }
}


#[link(name = "tr_dt35_pointlio__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__CalibStatus() -> *const std::ffi::c_void;
}

#[link(name = "tr_dt35_pointlio__rosidl_generator_c")]
extern "C" {
    fn tr_dt35_pointlio__msg__CalibStatus__init(msg: *mut CalibStatus) -> bool;
    fn tr_dt35_pointlio__msg__CalibStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<CalibStatus>, size: usize) -> bool;
    fn tr_dt35_pointlio__msg__CalibStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<CalibStatus>);
    fn tr_dt35_pointlio__msg__CalibStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<CalibStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<CalibStatus>) -> bool;
}

// Corresponds to tr_dt35_pointlio__msg__CalibStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 纠偏状态与校准前后位姿

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct CalibStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// 是否已经完成过至少一次硬校准
    pub calibrated: bool,

    /// 当前是否处于纠偏事件中（区域 + 速度 + DT35 有效）
    pub event_active: bool,

    /// 当前功能区
    pub region: rosidl_runtime_rs::String,

    /// 本次触发的区域名（无事件时为空）
    pub trigger: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_valid: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_yaw_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_rms: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dt35_inliers: i32,

    /// 校准前（上一帧实际发布出去的位姿）；校准生效后的下一帧，这里就等于校准结果
    /// yaw 为场地航向 ψ（0°=车头朝 +x）
    pub before_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_z: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_roll_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_pitch_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_yaw_deg: f32,

    /// 校准后（最终输出）位姿；yaw 同样为场地航向 ψ
    pub after_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_z: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_roll_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_pitch_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_yaw_deg: f32,

}



impl Default for CalibStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !tr_dt35_pointlio__msg__CalibStatus__init(&mut msg as *mut _) {
        panic!("Call to tr_dt35_pointlio__msg__CalibStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for CalibStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__CalibStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__CalibStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__CalibStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for CalibStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for CalibStatus where Self: Sized {
  const TYPE_NAME: &'static str = "tr_dt35_pointlio/msg/CalibStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__CalibStatus() }
  }
}


#[link(name = "tr_dt35_pointlio__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__ChassisPose() -> *const std::ffi::c_void;
}

#[link(name = "tr_dt35_pointlio__rosidl_generator_c")]
extern "C" {
    fn tr_dt35_pointlio__msg__ChassisPose__init(msg: *mut ChassisPose) -> bool;
    fn tr_dt35_pointlio__msg__ChassisPose__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ChassisPose>, size: usize) -> bool;
    fn tr_dt35_pointlio__msg__ChassisPose__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ChassisPose>);
    fn tr_dt35_pointlio__msg__ChassisPose__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ChassisPose>, out_seq: *mut rosidl_runtime_rs::Sequence<ChassisPose>) -> bool;
}

// Corresponds to tr_dt35_pointlio__msg__ChassisPose
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 底盘在场地系（map）中的位姿，laser_ctrl 对外的唯一输出。
/// 位置单位 m；姿态为底盘系 RPY，单位度。
/// yaw_deg 是 RPY 的 θ（底盘 x 轴的方位角），场地航向 ψ = yaw_deg + 90°。

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ChassisPose {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub z: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub roll_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pitch_deg: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub yaw_deg: f32,

}



impl Default for ChassisPose {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !tr_dt35_pointlio__msg__ChassisPose__init(&mut msg as *mut _) {
        panic!("Call to tr_dt35_pointlio__msg__ChassisPose__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ChassisPose {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__ChassisPose__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__ChassisPose__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { tr_dt35_pointlio__msg__ChassisPose__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ChassisPose {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ChassisPose where Self: Sized {
  const TYPE_NAME: &'static str = "tr_dt35_pointlio/msg/ChassisPose";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__tr_dt35_pointlio__msg__ChassisPose() }
  }
}


