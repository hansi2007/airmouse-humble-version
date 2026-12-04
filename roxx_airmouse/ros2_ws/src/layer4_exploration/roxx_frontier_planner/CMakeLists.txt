cmake_minimum_required(VERSION 3.8)
project(roxx_frontier_planner)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(roxx_interfaces REQUIRED)

include_directories(include)
add_executable(exploration_node
  src/exploration_node.cpp
  src/frontier_extractor.cpp
  src/reactive_selector.cpp
  src/fuel_tsp_tour.cpp)
ament_target_dependencies(exploration_node rclcpp nav_msgs geometry_msgs roxx_interfaces)

install(TARGETS exploration_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
ament_package()
