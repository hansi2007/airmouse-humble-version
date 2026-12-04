cmake_minimum_required(VERSION 3.8)
project(roxx_interfaces)

find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/SurvivorDetection.msg"
  "msg/SurvivorWorldXY.msg"
  "msg/FrontierTarget.msg"
  "msg/LandingTargetPose.msg"
  "msg/HealthTelemetry.msg"
  "srv/SetMissionMode.srv"
  "srv/SetOriginAnchor.srv"
  "srv/TriggerReturnHome.srv"
  "action/ExploreArea.action"
  "action/PrecisionLand.action"
  DEPENDENCIES std_msgs geometry_msgs
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()
