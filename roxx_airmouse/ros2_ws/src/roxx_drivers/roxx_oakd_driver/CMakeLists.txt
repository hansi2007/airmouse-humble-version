cmake_minimum_required(VERSION 3.8)
project(roxx_oakd_driver)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(roxx_interfaces REQUIRED)

add_executable(oakd_pipeline_node src/oakd_pipeline_node.cpp)
ament_target_dependencies(oakd_pipeline_node rclcpp sensor_msgs roxx_interfaces)

install(TARGETS oakd_pipeline_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
ament_package()
