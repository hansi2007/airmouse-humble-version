cmake_minimum_required(VERSION 3.8)
project(roxx_survivor_detector)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_python REQUIRED)
find_package(rclcpp REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(roxx_interfaces REQUIRED)

add_executable(human_xy_localizer src/human_xy_localizer.cpp)
ament_target_dependencies(human_xy_localizer rclcpp nav_msgs roxx_interfaces)

ament_python_install_package(${PROJECT_NAME})
install(TARGETS human_xy_localizer DESTINATION lib/${PROJECT_NAME})
install(PROGRAMS
  scripts/export_onnx_to_blob.py
  scripts/train_human_mannequin.py
  scripts/verify_blob_quantization.py
  roxx_survivor_detector/survivor_detector_node.py
  roxx_survivor_detector/survivor_map_reporter.py
  DESTINATION lib/${PROJECT_NAME})
ament_package()
