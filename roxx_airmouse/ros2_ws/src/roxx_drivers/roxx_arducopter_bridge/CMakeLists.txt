cmake_minimum_required(VERSION 3.8)
project(roxx_arducopter_bridge)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(mavros_msgs REQUIRED)
find_package(roxx_interfaces REQUIRED)

add_executable(arducopter_bridge_node src/arducopter_bridge_node.cpp)
ament_target_dependencies(arducopter_bridge_node rclcpp geometry_msgs mavros_msgs roxx_interfaces)

add_executable(vision_pose_injector src/vision_pose_injector.cpp)
ament_target_dependencies(vision_pose_injector rclcpp geometry_msgs nav_msgs)

install(TARGETS arducopter_bridge_node vision_pose_injector DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
ament_package()
