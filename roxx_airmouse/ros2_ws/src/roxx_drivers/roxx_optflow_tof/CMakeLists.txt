cmake_minimum_required(VERSION 3.8)
project(roxx_optflow_tof)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

add_library(optflow_math_hal STATIC src/optflow_i2c_hal.c src/metric_flow_math.c)
target_include_directories(optflow_math_hal PUBLIC src)

add_executable(optflow_tof_node src/optflow_tof_node.cpp src/optflow_sitl_bridge.cpp)
target_link_libraries(optflow_tof_node optflow_math_hal)
ament_target_dependencies(optflow_tof_node rclcpp nav_msgs sensor_msgs)

install(TARGETS optflow_tof_node DESTINATION lib/${PROJECT_NAME})
ament_package()
