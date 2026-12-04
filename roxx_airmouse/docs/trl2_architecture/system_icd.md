# ROXX AirMouse — System Interface Control Document (ROS 2 Humble)

## Core Topics
| Topic | Type | Publisher | Subscribers | QoS |
| :--- | :--- | :--- | :--- | :--- |
| `/oakd/rgb/image_raw` | `sensor_msgs/Image` | `roxx_oakd_driver` | `roxx_survivor_detector`, `roxx_gcs_bridge` | SensorData |
| `/oakd/stereo/depth` | `sensor_msgs/Image` | `roxx_oakd_driver` | `roxx_survivor_detector`, `roxx_rtabmap` | SensorData |
| `/scan` | `sensor_msgs/LaserScan` | `roxx_rplidar_driver` | `roxx_cartographer`, `roxx_lidar_odom`, Nav2 | SensorData |
| `/optflow/odom` | `nav_msgs/Odometry` | `roxx_optflow_tof` | `roxx_state_fusion` | SensorData |
| `/tof/range` | `sensor_msgs/Range` | `roxx_optflow_tof` | `roxx_state_fusion`, `roxx_landing_ctrl` | SensorData |
| `/downward_cam/image_raw` | `sensor_msgs/Image` | `roxx_downward_cam` | `roxx_marker_detector` | SensorData |
| `/odometry/filtered` | `nav_msgs/Odometry` | `roxx_gtsam_align` | `roxx_arducopter_bridge`, Nav2, `roxx_survivor_detector` | Reliable |
| `/mavros/vision_pose/pose` | `geometry_msgs/PoseStamped` | `vision_pose_injector` | MAVROS -> ArduCopter EKF3 (`30+ Hz` target) | Reliable |
| `/roxx/survivors/world_xy` | `roxx_interfaces/SurvivorWorldXY` | `human_xy_localizer` | `survivor_map_reporter`, `roxx_gcs_bridge` | Reliable |
| `/roxx/mission/health` | `roxx_interfaces/HealthTelemetry` | `roxx_watchdog_rs` | `mission_bt_client`, `roxx_gcs_bridge` | Reliable |

## Services & Actions
- `/roxx/mission/set_mode` (`roxx_interfaces/srv/SetMissionMode`)
- `/roxx/origin/set_anchor` (`roxx_interfaces/srv/SetOriginAnchor`)
- `/roxx/mission/trigger_rth` (`roxx_interfaces/srv/TriggerReturnHome`)
- `/roxx/explore_area` (`roxx_interfaces/action/ExploreArea`)
- `/roxx/precision_land` (`roxx_interfaces/action/PrecisionLand`)
