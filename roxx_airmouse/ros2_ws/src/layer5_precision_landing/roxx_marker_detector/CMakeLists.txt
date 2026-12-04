cmake_minimum_required(VERSION 3.8)
project(roxx_marker_detector)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(roxx_interfaces REQUIRED)
find_package(OpenCV QUIET)

add_executable(marker_detector_node src/marker_detector_node.cpp src/nested_aruco_pnp.cpp)
ament_target_dependencies(marker_detector_node rclcpp sensor_msgs geometry_msgs roxx_interfaces)

add_executable(aruco_origin_anchor src/aruco_origin_anchor.cpp)
ament_target_dependencies(aruco_origin_anchor rclcpp roxx_interfaces)

if(OpenCV_FOUND)
  target_link_libraries(marker_detector_node ${OpenCV_LIBRARIES})
  target_compile_definitions(marker_detector_node PRIVATE HAVE_OPENCV=1)
endif()

install(TARGETS marker_detector_node aruco_origin_anchor DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
ament_package()
