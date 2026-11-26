cmake_minimum_required(VERSION 3.8)
project(roomba)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(twist_mux REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/Battery.srv"
)

add_executable(battery_server server_client/server.cpp)
ament_target_dependencies(battery_server 
  rclcpp
  geometry_msgs
  std_msgs
)

add_executable(battery_client server_client/client.cpp)
ament_target_dependencies(battery_client
  rclcpp
)

rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} rosidl_typesupport_cpp)

target_link_libraries(battery_server "${cpp_typesupport_target}")
target_link_libraries(battery_client "${cpp_typesupport_target}")

install(TARGETS
  battery_server
  battery_client
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY urdf config rviz world launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
