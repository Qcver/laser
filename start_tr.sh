#!/usr/bin/env bash
#
# 一键按顺序启动 TR 定位链路：
#   1) Livox Mid-360 驱动
#   2) Point-LIO
#   3) tr_dt35_pointlio（chassis_odom_global + dt35_receiver + dt35_solver + laser_ctrl）
#
# 每步开一个独立终端，前一个起来后等几秒再起下一个。任一步失败不影响后续窗口。
# 用法：
#   ./start_tr.sh            # 默认不启动 rviz
#   RVIZ=true ./start_tr.sh  # 需要看点云时打开 rviz
#
# 关掉某个节点：在该终端 Ctrl-C；窗口会留在原地，方便看日志。

set -u

ROS_SETUP=/opt/ros/humble/setup.bash
LIVOX_SETUP=/home/qcver/livox_ws/install/setup.bash
POINTLIO_SETUP=/home/qcver/point_lio/install/setup.bash
LASER_SETUP=/home/qcver/laser/install/setup.bash

RVIZ="${RVIZ:-false}"
DRIVER_DELAY="${DRIVER_DELAY:-3}"
LIO_DELAY="${LIO_DELAY:-5}"

if ! command -v gnome-terminal >/dev/null 2>&1; then
  echo "未找到 gnome-terminal，请按下面三条命令手动开三个终端：" >&2
  echo "  ros2 launch livox_ros_driver2 msg_MID360_launch.py" >&2
  echo "  ros2 launch point_lio mapping_mid360.launch.py rviz:=${RVIZ}" >&2
  echo "  ros2 launch tr_dt35_pointlio tr_dt35_bringup.launch.py" >&2
  exit 1
fi

common_env="source ${ROS_SETUP} && source ${LIVOX_SETUP} && source ${POINTLIO_SETUP} && source ${LASER_SETUP}"

open_term() {
  local title="$1"
  local body="$2"
  gnome-terminal --window --title="${title}" -- bash -lc "${common_env} && ${body}; echo; echo '[${title}] 已退出，窗口保留'; exec bash"
}

echo "[1/3] 启动 Mid-360 驱动..."
open_term "TR-1 Livox Mid360" "ros2 launch livox_ros_driver2 msg_MID360_launch.py"
sleep "${DRIVER_DELAY}"

echo "[2/3] 启动 Point-LIO..."
open_term "TR-2 Point-LIO" "ros2 launch point_lio mapping_mid360.launch.py rviz:=${RVIZ}"
sleep "${LIO_DELAY}"

echo "[3/3] 启动 tr_dt35_pointlio..."
open_term "TR-3 dt35 + laser_ctrl" "ros2 launch tr_dt35_pointlio tr_dt35_bringup.launch.py"

echo "三个终端已按顺序拉起。检查位姿："
echo "  ros2 topic echo /global/chassis_odom --once"
echo "检查校准状态："
echo "  ros2 topic echo /tr/calib_status --once"
