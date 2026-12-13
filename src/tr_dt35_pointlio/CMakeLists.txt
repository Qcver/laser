cmake_minimum_required(VERSION 3.8)
project(tr_dt35_pointlio)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(Threads REQUIRED)

# ---------------- 消息 ----------------
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Dt35Pose.msg"
  "msg/CalibStatus.msg"
  "msg/ChassisPose.msg"
  DEPENDENCIES std_msgs
)

rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} "rosidl_typesupport_cpp")

include_directories(include)

# ---------------- 雷达位姿 -> 场地系底盘位姿 ----------------
# 注意：坐标系规定与 lio_naver/global_chassis_odom 不同（map 就是场地系），
# 所以本包自己实现一份，不复用 lio_naver 的可执行文件。
add_executable(chassis_odom_global src/chassis_odom_global.cpp)
ament_target_dependencies(chassis_odom_global rclcpp nav_msgs geometry_msgs tf2 tf2_ros)

# ---------------- DT35 接收（UDP -> /dt35/ranges） ----------------
add_executable(dt35_receiver src/dt35_receiver.cpp)
ament_target_dependencies(dt35_receiver rclcpp std_msgs)
target_link_libraries(dt35_receiver Threads::Threads)

# ---------------- DT35 全局位姿解算 ----------------
add_executable(dt35_solver src/dt35_solver.cpp)
ament_target_dependencies(dt35_solver rclcpp nav_msgs geometry_msgs std_msgs)
target_link_libraries(dt35_solver
  yaml-cpp
  Eigen3::Eigen
  "${cpp_typesupport_target}"
)

# ---------------- 纠偏决策 / 最终位姿输出 ----------------
add_executable(laser_ctrl src/laser_ctrl.cpp)
ament_target_dependencies(laser_ctrl rclcpp nav_msgs geometry_msgs std_msgs tf2 tf2_ros)
target_link_libraries(laser_ctrl
  yaml-cpp
  Eigen3::Eigen
  "${cpp_typesupport_target}"
)

install(TARGETS
  chassis_odom_global
  dt35_receiver
  dt35_solver
  laser_ctrl
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_export_dependencies(rosidl_default_runtime)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
