cmake_minimum_required(VERSION 3.8)
project(roxx_rplidar_driver)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

add_library(rplidar_serial STATIC src/rplidar_serial.c)
target_include_directories(rplidar_serial PUBLIC src)

add_executable(rplidar_node src/rplidar_node.cpp)
target_link_libraries(rplidar_node rplidar_serial)
ament_target_dependencies(rplidar_node rclcpp sensor_msgs)

install(TARGETS rplidar_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
ament_package()
