#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to tr_dt35_pointlio__msg__Dt35Pose
/// DT35 解算出的底盘中心绝对位姿（场地系）

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Dt35Pose {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// 解算是否通过验收
    pub valid: bool,

    /// valid=false 时的原因：stale/outside_zone/no_dt35/no_solution/rms/lambda/out_of_field/heading_dev
    pub reason: std::string::String,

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
    pub region: std::string::String,

}



impl Default for Dt35Pose {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Dt35Pose::default())
  }
}

impl rosidl_runtime_rs::Message for Dt35Pose {
  type RmwMsg = super::msg::rmw::Dt35Pose;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        valid: msg.valid,
        reason: msg.reason.as_str().into(),
        yaw_fixed: msg.yaw_fixed,
        x: msg.x,
        y: msg.y,
        yaw_deg: msg.yaw_deg,
        rms: msg.rms,
        inliers: msg.inliers,
        lambda_min: msg.lambda_min,
        region: msg.region.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      valid: msg.valid,
        reason: msg.reason.as_str().into(),
      yaw_fixed: msg.yaw_fixed,
      x: msg.x,
      y: msg.y,
      yaw_deg: msg.yaw_deg,
      rms: msg.rms,
      inliers: msg.inliers,
      lambda_min: msg.lambda_min,
        region: msg.region.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      valid: msg.valid,
      reason: msg.reason.to_string(),
      yaw_fixed: msg.yaw_fixed,
      x: msg.x,
      y: msg.y,
      yaw_deg: msg.yaw_deg,
      rms: msg.rms,
      inliers: msg.inliers,
      lambda_min: msg.lambda_min,
      region: msg.region.to_string(),
    }
  }
}


// Corresponds to tr_dt35_pointlio__msg__CalibStatus
/// 纠偏状态与校准前后位姿

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct CalibStatus {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// 是否已经完成过至少一次硬校准
    pub calibrated: bool,

    /// 当前是否处于纠偏事件中（区域 + 速度 + DT35 有效）
    pub event_active: bool,

    /// 当前功能区
    pub region: std::string::String,

    /// 本次触发的区域名（无事件时为空）
    pub trigger: std::string::String,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::CalibStatus::default())
  }
}

impl rosidl_runtime_rs::Message for CalibStatus {
  type RmwMsg = super::msg::rmw::CalibStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        calibrated: msg.calibrated,
        event_active: msg.event_active,
        region: msg.region.as_str().into(),
        trigger: msg.trigger.as_str().into(),
        dt35_valid: msg.dt35_valid,
        dt35_x: msg.dt35_x,
        dt35_y: msg.dt35_y,
        dt35_yaw_deg: msg.dt35_yaw_deg,
        dt35_rms: msg.dt35_rms,
        dt35_inliers: msg.dt35_inliers,
        before_x: msg.before_x,
        before_y: msg.before_y,
        before_z: msg.before_z,
        before_roll_deg: msg.before_roll_deg,
        before_pitch_deg: msg.before_pitch_deg,
        before_yaw_deg: msg.before_yaw_deg,
        after_x: msg.after_x,
        after_y: msg.after_y,
        after_z: msg.after_z,
        after_roll_deg: msg.after_roll_deg,
        after_pitch_deg: msg.after_pitch_deg,
        after_yaw_deg: msg.after_yaw_deg,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      calibrated: msg.calibrated,
      event_active: msg.event_active,
        region: msg.region.as_str().into(),
        trigger: msg.trigger.as_str().into(),
      dt35_valid: msg.dt35_valid,
      dt35_x: msg.dt35_x,
      dt35_y: msg.dt35_y,
      dt35_yaw_deg: msg.dt35_yaw_deg,
      dt35_rms: msg.dt35_rms,
      dt35_inliers: msg.dt35_inliers,
      before_x: msg.before_x,
      before_y: msg.before_y,
      before_z: msg.before_z,
      before_roll_deg: msg.before_roll_deg,
      before_pitch_deg: msg.before_pitch_deg,
      before_yaw_deg: msg.before_yaw_deg,
      after_x: msg.after_x,
      after_y: msg.after_y,
      after_z: msg.after_z,
      after_roll_deg: msg.after_roll_deg,
      after_pitch_deg: msg.after_pitch_deg,
      after_yaw_deg: msg.after_yaw_deg,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      calibrated: msg.calibrated,
      event_active: msg.event_active,
      region: msg.region.to_string(),
      trigger: msg.trigger.to_string(),
      dt35_valid: msg.dt35_valid,
      dt35_x: msg.dt35_x,
      dt35_y: msg.dt35_y,
      dt35_yaw_deg: msg.dt35_yaw_deg,
      dt35_rms: msg.dt35_rms,
      dt35_inliers: msg.dt35_inliers,
      before_x: msg.before_x,
      before_y: msg.before_y,
      before_z: msg.before_z,
      before_roll_deg: msg.before_roll_deg,
      before_pitch_deg: msg.before_pitch_deg,
      before_yaw_deg: msg.before_yaw_deg,
      after_x: msg.after_x,
      after_y: msg.after_y,
      after_z: msg.after_z,
      after_roll_deg: msg.after_roll_deg,
      after_pitch_deg: msg.after_pitch_deg,
      after_yaw_deg: msg.after_yaw_deg,
    }
  }
}


// Corresponds to tr_dt35_pointlio__msg__ChassisPose
/// 底盘在场地系（map）中的位姿，laser_ctrl 对外的唯一输出。
/// 位置单位 m；姿态为底盘系 RPY，单位度。
/// yaw_deg 是 RPY 的 θ（底盘 x 轴的方位角），场地航向 ψ = yaw_deg + 90°。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ChassisPose {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ChassisPose::default())
  }
}

impl rosidl_runtime_rs::Message for ChassisPose {
  type RmwMsg = super::msg::rmw::ChassisPose;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        x: msg.x,
        y: msg.y,
        z: msg.z,
        roll_deg: msg.roll_deg,
        pitch_deg: msg.pitch_deg,
        yaw_deg: msg.yaw_deg,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      x: msg.x,
      y: msg.y,
      z: msg.z,
      roll_deg: msg.roll_deg,
      pitch_deg: msg.pitch_deg,
      yaw_deg: msg.yaw_deg,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      x: msg.x,
      y: msg.y,
      z: msg.z,
      roll_deg: msg.roll_deg,
      pitch_deg: msg.pitch_deg,
      yaw_deg: msg.yaw_deg,
    }
  }
}


