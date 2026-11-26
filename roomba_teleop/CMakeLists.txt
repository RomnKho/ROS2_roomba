cmake_minimum_required(VERSION 3.8)
project(roomba_teleop)

find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(roomba_teleop src/roomba_teleop.cpp)

ament_target_dependencies(roomba_teleop
    rclcpp
    geometry_msgs
)

install(TARGETS
  roomba_teleop
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
