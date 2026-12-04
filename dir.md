# `roxx_airmouse/` — Full Repository Directory Specification (`.md`)
### Target Environment: **Ubuntu 22.04.5 LTS (Jammy) · ROS 2 Humble · WSL2 (`Linux 6.18.58.1-microsoft-standard-WSL2`)**

> **Project:** NIDAR AirMouse · Track 1 (**ROXX**)  
> **Primary Blueprint Source:** `roxx_airmouse_A3_architecture_plan (1).pdf` (adapted for **ROS 2 Humble** on **Ubuntu 22.04.5 LTS / WSL2**)  
> **Status Notice:** This `.md` is a **proposed repository blueprint** tailored to your Ubuntu 22.04.5 + ROS 2 Humble + WSL2 setup. No `roxx_airmouse/` source files exist on disk yet; unmeasured hardware metrics remain `TBD – MEASURE`.

---

## 1. Key Adaptations for Ubuntu 22.04.5 LTS + ROS 2 Humble + WSL2

| Area | Original Blueprint (Pi 5 / Jazzy) | Adaptation for **Jammy + ROS 2 Humble + WSL2** |
| :--- | :--- | :--- |
| **ROS 2 Distro & Toolchain** | ROS 2 Jazzy (Ubuntu 24.04, Python 3.12) | **ROS 2 Humble** (Ubuntu 22.04.5 LTS, Python **3.10**, GCC **11.4**, CMake **3.22**) |
| **Gazebo Simulation** | Gazebo Harmonic (`gz-sim` 8) | **Gazebo Fortress** (`ros-humble-ros-gz` / `ign gazebo`) via `ros_gz_bridge` |
| **Nav2 & BehaviorTree** | Jazzy Nav2 + BehaviorTree.CPP v4 | **Humble Nav2** + **BehaviorTree.CPP v3.8** (`BTCPP_format="3"` XML syntax in `behavior_trees/*.xml`) |
| **DDS / Discovery** | `ROS_AUTOMATIC_DISCOVERY_RANGE` | **`ROS_LOCALHOST_ONLY=1`** (Humble env var) + `cyclonedds_wsl2.xml` to avoid WSL2 Hyper-V vEthernet multicast drops |
| **USB Hardware (`OAK-D`, `RPLIDAR`, `FCU`)** | Direct Pi 5 USB3 / UART | On WSL2 (`6.18.58.1-microsoft-standard-WSL2`), attach USB devices via Windows **`usbipd-win`** (`usbipd attach --wsl`) |
| **CSI-2 Pi Cam & I2C OptFlow/ToF** | `Picamera2` CSI-2 & `/dev/i2c-*` on Pi 5 | No CSI-2 / raw Pi I2C inside WSL2 → `roxx_downward_cam` & `roxx_optflow_tof` expose a **Gazebo/UVC SITL bridge mode** on `x86_64` WSL2 while keeping Pi 5 `arm64` HAL files guarded |
| **Display (RViz2 / Gazebo)** | Native Linux / headless | Uses **WSLg** (Wayland/X11 + D3D12 Mesa) with env profile in `tools/wsl2/wsl2_env.sh` |

---

## 2. Full Directory Tree (`roxx_airmouse/` — ROS 2 Humble + WSL2 Edition)

```text
roxx_airmouse/                                          # Root monorepo (NIDAR AirMouse · Track 1)
├── .gitignore
├── README.md
├── .env.humble_wsl2                                    # [HUMBLE/WSL2] Exports ROS_DISTRO=humble, RMW_IMPLEMENTATION, ROS_LOCALHOST_ONLY=1
│
├── docs/                                               # TRL evidence, architecture & verification docs
│   ├── trl1/
│   │   ├── TRL1_Evidence_Phase1.pdf                    # 32 primary TRL 1 evidence papers (#1–#32)
│   │   ├── layer_gap_matrix.md                         # Summarizes "Limitation / gap for our setup"
│   │   └── references.bib                              # IEEE citations from the 32 papers
│   ├── trl2_architecture/
│   │   ├── system_icd.md                               # Topics, services, actions & Humble QoS contracts
│   │   ├── tf_tree_spec.md                             # Frame hierarchy (world[ArUco 0,0,0] -> odom -> base_link)
│   │   ├── compute_budget_pi5.md                       # Pi 5 core pinning + Myriad X VPU offload budget
│   │   └── humble_wsl2_dev_setup.md                    # [HUMBLE/WSL2] Jammy APT deps, usbipd-win & WSLg guide
│   └── validation_plans/
│       ├── corridor_1m_test_plan.md                    # 1 m corridor clearance validation
│       ├── endurance_30min_test_plan.md                # 30-min sortie & reserve verification
│       └── thermal_bench_plan.md                       # Pi 5 thermal soak & throttling plan
│
├── hardware/                                           # Mechanical, wiring, CAD, URDF & calibration
│   ├── bom/
│   │   └── roxx_bom.csv                                # Bill of materials & mass budget placeholders
│   ├── urdf/
│   │   ├── roxx_drone.urdf.xacro                       # Top-level robot description & TF mounts
│   │   ├── sensors_oakd_rplidar.xacro                  # OAK-D Lite + RPLIDAR A1 mount offsets
│   │   └── downward_cam_optflow.xacro                  # Downward Pi Cam + OptFlow/ToF offsets
│   └── calibration/
│       ├── aprilgrid_target.yaml                       # Calibration target geometry
│       ├── oakd_intrinsics/                            # [NEW] OAK-D Lite camera parameters (K, D, baseline)
│       │   ├── extract_oakd_calib.py                   # Reads factory/calibrated OAK-D EEPROM params
│       │   └── oakd_intrinsics.yaml                    # Saved K, D, stereo baseline for XY projection
│       ├── oakd_imu_kalibr/                            # Paper #7: temporal + spatial camera-IMU calib
│       │   ├── run_kalibr_calib.sh
│       │   ├── kalibr_camchain_imu.yaml
│       │   └── imu_noise_allan.py                      # Allan variance script for IMU noise params
│       ├── oakd_rplidar_extrinsics/                    # Paper #8: camera-to-2D-LiDAR extrinsics
│       │   ├── calibrate_cam_lidar.cpp
│       │   └── cam_to_lidar_tf.yaml
│       └── downward_cam_intrinsics/                    # Intrinsics for downward Pi Camera landing
│           ├── calibrate_picam.py
│           └── picam_intrinsics.yaml
│
├── ros2_ws/                                            # ROS 2 Humble workspace (Ubuntu 22.04.5 Jammy)
│   └── src/
│       ├── roxx_bringup/                               # Top-level launch files & global configs
│       │   ├── package.xml                             # Humble format 3 dependencies
│       │   ├── CMakeLists.txt
│       │   ├── launch/
│       │   │   ├── full_mission.launch.py              # Launches drivers + Layers 1–6 (Pi 5 / target)
│       │   │   ├── sensors_only.launch.py              # Bench & rosbag2 capture launch (USB via usbipd on WSL2)
│       │   │   ├── mapping_teleop.launch.py            # Manual flight SLAM validation
│       │   │   └── wsl2_sitl_mission.launch.py         # [HUMBLE/WSL2] Full stack w/ Gazebo Fortress + SITL mocks
│       │   └── config/
│       │       ├── global_frames.yaml                  # Sets aruco_origin = (0,0,0) frame anchor
│       │       ├── qos_profiles.yaml                   # Humble rclcpp::SensorDataQoS / Reliable QoS
│       │       ├── cyclonedds_wsl2.xml                 # [HUMBLE/WSL2] Loopback-pinned CycloneDDS for WSL2
│       │       └── pi5_cpu_affinity.yaml               # Core isolation when deployed on Raspberry Pi 5
│       │
│       ├── roxx_interfaces/                            # Custom ROS 2 Humble IDL definitions (rosidl_default_generators)
│       │   ├── package.xml
│       │   ├── CMakeLists.txt
│       │   ├── msg/
│       │   │   ├── SurvivorDetection.msg               # Class, confidence, 2D bbox, timestamp
│       │   │   ├── SurvivorWorldXY.msg                 # [NEW] World (X,Y,Z) relative to ArUco (0,0,0)
│       │   │   ├── FrontierTarget.msg                  # Frontier centroid, info gain, yaw
│       │   │   ├── LandingTargetPose.msg               # ArUco 6-DoF pose, marker ID, lock status
│       │   │   └── HealthTelemetry.msg                 # CPU%, temp, battery, sensor rates
│       │   ├── srv/
│       │   │   ├── SetMissionMode.srv                  # Start / Pause / Abort mission mode transition
│       │   │   ├── SetOriginAnchor.srv                 # [NEW] Locks/resets ArUco world origin (0,0,0)
│       │   │   └── TriggerReturnHome.srv               # Triggers autonomous RTL to (0,0,0)
│       │   └── action/
│       │       ├── ExploreArea.action                  # Autonomous exploration action contract
│       │       └── PrecisionLand.action                # ArUco search -> align -> descend action
│       │
│       ├── roxx_drivers/                               # Hardware & Autopilot I/O (w/ WSL2 SITL/USB guards)
│       │   ├── roxx_arducopter_bridge/                 # ros-humble-mavros bridge to ArduCopter (EKF3)
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   ├── arducopter_bridge_node.cpp      # GUIDED/RTL/LAND mode & arming interface
│       │   │   │   └── vision_pose_injector.cpp        # Sends /mavros/vision_pose/pose at 30+ Hz
│       │   │   └── config/
│       │   │       └── apm_ekf3_params.parm            # ArduCopter EKF3 non-GPS indoor parameters
│       │   │
│       │   ├── roxx_oakd_driver/                       # ros-humble-depthai-ros wrapper (Stereo+RGB+Depth+VPU)
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   └── oakd_pipeline_node.cpp          # Stereo pair, RGB, aligned depth, IMU & NN
│       │   │   └── config/
│       │   │       └── oakd_lite.yaml
│       │   │
│       │   ├── roxx_rplidar_driver/                    # RPLIDAR A1 2D scan publisher (/dev/ttyUSB* via usbipd on WSL2)
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   ├── rplidar_serial.c                # Low-level UART/USB serial frame reader
│       │   │   │   ├── rplidar_serial.h
│       │   │   │   └── rplidar_node.cpp                # Publishes sensor_msgs/LaserScan (/scan)
│       │   │   └── config/
│       │   │       └── rplidar_a1.yaml
│       │   │
│       │   ├── roxx_optflow_tof/                       # Paper #6: metric optical-flow + ToF fallback
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt                      # Conditionally compiles Pi I2C HAL vs WSL2 SITL mock
│       │   │   └── src/
│       │   │       ├── optflow_i2c_hal.c               # Low-level I2C/UART register & CRC read (Pi target)
│       │   │       ├── optflow_i2c_hal.h
│       │   │       ├── metric_flow_math.c              # Gyro-compensated & ToF-scaled velocity
│       │   │       ├── optflow_tof_node.cpp            # Publishes nav_msgs/Odometry & Range
│       │   │       └── optflow_sitl_bridge.cpp         # [HUMBLE/WSL2] Bridges Gazebo flow+range in SITL
│       │   │
│       │   └── roxx_downward_cam/                      # Downward camera driver for exit landing
│       │       ├── package.xml
│       │       ├── setup.py
│       │       └── roxx_downward_cam/
│       │           ├── __init__.py
│       │           ├── picam2_node.py                  # Pi 5 CSI-2 Picamera2 -> Image + CameraInfo
│       │           └── uvc_or_sim_cam_node.py          # [HUMBLE/WSL2] UVC webcam / Gazebo cam fallback
│       │
│       ├── layer1_state_estimation/                    # Papers #1, #4, #5, #6, #7, #8, #25, #27 + GTSAM
│       │   ├── roxx_vio/                               # Stereo VIO + IMU feature prediction
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── include/roxx_vio/
│       │   │   │   └── imu_feature_predictor.hpp
│       │   │   ├── src/
│       │   │   │   ├── imu_feature_predictor.cpp       # Paper #27: IMU-guided tracking
│       │   │   │   └── stereo_vio_node.cpp             # Basalt/VINS wrapper for OAK-D Lite
│       │   │   └── config/
│       │   │       └── vio_oakd_params.yaml
│       │   │
│       │   ├── roxx_lidar_odom/                        # 2D scan-matching odometry fallback
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   └── src/
│       │   │       ├── icp_scan_matcher.cpp
│       │   │       └── lidar_odom_node.cpp
│       │   │
│       │   ├── roxx_state_fusion/                      # EKF/UKF fusing VIO + OptFlow/ToF + IMU (ros-humble-robot-localization)
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   ├── health_gated_ekf.cpp            # Deweights VIO on low-texture motion blur
│       │   │   │   └── state_fusion_node.cpp
│       │   │   └── config/
│       │   │       └── robot_localization_ekf.yaml
│       │   │
│       │   └── roxx_gtsam_align/                       # [NEW] GTSAM 4.x alignment (VIO + Depth + Origin)
│       │       ├── package.xml
│       │       ├── CMakeLists.txt
│       │       ├── include/roxx_gtsam_align/
│       │       │   └── gtsam_factor_graph.hpp
│       │       ├── src/
│       │       │   └── gtsam_pose_graph_node.cpp       # iSAM2 graph w/ ArUco (0,0,0) prior factor
│       │       └── config/
│       │           └── gtsam_params.yaml
│       │
│       ├── layer2_mapping/                             # Papers #3, #9, #26, #28
│       │   ├── roxx_cartographer/                      # ros-humble-cartographer-ros (2D LiDAR SLAM)
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   └── corridor_map_filter.cpp         # Submap filtering & 2D inflation prep
│       │   │   └── config/
│       │   │       └── roxx_rplidar_2d.lua             # 5 cm resolution, branch-and-bound loop closure
│       │   │
│       │   └── roxx_rtabmap/                           # ros-humble-rtabmap-ros (3D vertical clearance)
│       │       ├── package.xml
│       │       ├── CMakeLists.txt
│       │       ├── src/
│       │       │   └── vertical_clearance_node.cpp     # Flags overhead/floor hazards in 1 m corridors
│       │       └── config/
│       │           └── rtabmap_indoor.yaml
│       │
│       ├── layer3_survivor_detection/                  # Papers #16, #17 + OAK-D Camera Params XY
│       │   ├── models/
│       │   │   ├── yolov6n_survivor.onnx
│       │   │   ├── yolov6n_survivor_shaves6.blob       # Compiled for OAK-D Lite Myriad X VPU
│       │   │   └── labels.txt
│       │   └── roxx_survivor_detector/
│       │       ├── package.xml
│       │       ├── CMakeLists.txt
│       │       ├── setup.py
│       │       ├── scripts/
│       │       │   └── export_onnx_to_blob.py          # Compiles YOLOv6n to Myriad X .blob (Python 3.10)
│       │       ├── src/                                # [NEW]
│       │       │   └── human_xy_localizer.cpp          # Transforms depth ray via GTSAM T_world_cam
│       │       └── roxx_survivor_detector/
│       │           ├── __init__.py
│       │           ├── oakd_camera_params.py           # [NEW] Loads K, D intrinsics & extrinsics
│       │           ├── depth_projection.py             # K^-1 * [u,v,1]^T * d -> camera 3D point
│       │           ├── survivor_dedup.py               # Spatial NMS in world (X,Y) frame
│       │           ├── survivor_map_reporter.py        # [NEW] Logs/publishes XY rel to (0,0,0)
│       │           └── survivor_detector_node.py       # Uses Myriad X .blob (HW) or ONNX CPU (WSL2 SITL)
│       │
│       ├── layer4_exploration/                         # Papers #2, #10, #11, #12, #13, #22, #23, #24
│       │   ├── roxx_frontier_planner/                  # Yamauchi / reactive / FUEL frontier selection
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── include/roxx_frontier_planner/
│       │   │   │   ├── frontier_extractor.hpp
│       │   │   │   └── fuel_tsp_tour.hpp               # Paper #13: incremental frontier tour
│       │   │   ├── src/
│       │   │   │   ├── frontier_extractor.cpp
│       │   │   │   ├── reactive_selector.cpp           # Paper #11: min velocity-change selection
│       │   │   │   ├── fuel_tsp_tour.cpp
│       │   │   │   └── exploration_node.cpp
│       │   │   └── config/
│       │   │       └── frontier_params.yaml
│       │   │
│       │   └── roxx_nbv_3d/                            # Receding-horizon viewpoint scoring (1 m safe)
│       │       ├── package.xml
│       │       ├── CMakeLists.txt
│       │       └── src/
│       │           ├── rrt_nbv_sampler.cpp             # Paper #12: RRT-based NBV branch scoring
│       │           └── nbv_planner_node.cpp
│       │
│       ├── layer5_precision_landing/                   # Papers #18–#21, #30–#32 + ArUco (0,0,0)
│       │   ├── markers/
│       │   │   ├── generate_nested_aruco.py            # Generates multi-size exit-marker SVG/PDF
│       │   │   └── exit_marker_nested.svg
│       │   ├── roxx_marker_detector/                   # OpenCV 4.5 (Jammy) ArUco 6-DoF pose & origin anchor
│       │   │   ├── package.xml
│       │   │   ├── CMakeLists.txt
│       │   │   ├── src/
│       │   │   │   ├── nested_aruco_pnp.cpp            # Papers #20, #30, #32: multi-scale PnP pose
│       │   │   │   ├── aruco_origin_anchor.cpp         # [NEW] Sets ArUco pad as world origin (0,0,0)
│       │   │   │   └── marker_detector_node.cpp
│       │   │   └── config/
│       │   │       └── aruco_origin_params.yaml        # [NEW] Marker ID, physical size, (0,0,0) pose
│       │   └── roxx_landing_ctrl/                      # Search -> align -> descent controller
│       │       ├── package.xml
│       │       ├── setup.py
│       │       └── roxx_landing_ctrl/
│       │           ├── __init__.py
│       │           ├── landing_pid.py                  # Lateral XY alignment + descent rate law
│       │           └── landing_sm_node.py              # Action server for PrecisionLand.action
│       │
│       └── layer6_nav_planning/                        # Papers #14, #15, #29 (ROS 2 Humble Nav2 + BT v3)
│           ├── roxx_nav2_config/                       # ros-humble-navigation2 configs for 1 m corridors
│           │   ├── package.xml
│           │   ├── CMakeLists.txt
│           │   ├── src/
│       │   │   │   └── corridor_astar_plugin.cpp       # Paper #15: Humble nav2_core::GlobalPlanner plugin
│           │   └── config/
│           │       ├── nav2_params_1m.yaml             # Humble Nav2 parameters (BT v3 plugin list)
│           │       └── costmap_layers.yaml
│           ├── behavior_trees/                         # BehaviorTree.CPP v3.8 (Humble native)
│           │   ├── roxx_sar_mission.xml                # Anchor(0,0,0) -> Explore -> Detect -> RTL -> Land
│           │   └── recovery_corridor.xml               # Hover-backout & yaw-scan recovery
│           └── roxx_mission_manager/                   # Lifecycle, battery & safety supervisor
│               ├── package.xml
│               ├── setup.py
│               ├── roxx_mission_manager/
│               │   ├── __init__.py
│               │   ├── mission_bt_client.py            # Coordinates Explore/Return/Land transitions
│               │   └── battery_endurance_guard.py      # Triggers RTL before 30-min reserve limit
│               └── roxx_watchdog_rs/                   # Rust safety & flight-blackbox daemon
│                   ├── Cargo.toml
│                   └── src/
│                       ├── main.rs                     # Heartbeat monitor + thermal/WSL2-mock guard
│                       └── blackbox_log.rs             # Lock-free binary flight log writer
│
├── simulation/                                         # Gazebo Fortress (ros-humble-ros-gz) + ArduCopter SITL
│   ├── worlds/
│   │   ├── corridor_1m_maze.sdf                        # SDF 1.8 (Gazebo Fortress compatible) 1 m maze
│   │   └── exit_aruco_room.sdf                         # Room with nested ArUco pad at (0,0,0)
│   ├── models/
│   │   ├── roxx_quad/
│   │   │   └── model.sdf                               # AirMouse quad w/ OAK-D, RPLIDAR & downward cam
│   │   └── survivor_mannequin/
│   │       └── model.sdf
│   ├── config/
│   │   └── ros_gz_bridge.yaml                          # [HUMBLE/WSL2] Topic bridge (Fortress <-> Humble)
│   └── launch/
│       ├── sitl_arducopter.sh                          # Starts ArduCopter SITL + Gazebo Fortress (WSLg)
│       └── sim_full_stack.launch.py                    # Launches ros_gz_sim + bridge + Layers 1–6
│
└── tools/                                              # Benchmarking, WSL2 helpers & field utilities
    ├── wsl2/                                           # [HUMBLE/WSL2] Windows/WSL2 integration utilities
    │   ├── wsl2_env.sh                                 # Sources /opt/ros/humble + CYCLONEDDS_URI + WSLg GL
    │   ├── install_humble_deps.sh                      # APT/rosdep installer for Ubuntu 22.04.5 Jammy
    │   └── usbipd_attach.ps1                           # PowerShell helper: binds OAK-D, RPLIDAR & FCU to WSL2
    ├── benchmarks/
    │   ├── pi5_resource_monitor.py                     # Logs CPU%, RAM, throttle & SoC temp
    │   ├── myriadx_fps_latency.py                      # Measures YOLOv6n FPS & end-to-end latency
    │   └── latency_probe.rs                            # High-precision ROS 2 DDS pub->sub jitter probe
    ├── bag_scripts/
    │   ├── record_mission_bag.sh                       # Records minimal compressed rosbag2 (sqlite3/mcap)
    │   ├── eval_ate_rpe.py                             # Computes ATE/RPE trajectory drift vs GT
    │   └── eval_human_xy_error.py                      # [NEW] Evaluates human (X,Y) accuracy vs GT
    └── flight_checklists/
        ├── preflight_checklist.md
        └── endurance_log_template.csv
```

---

## 3. Optional `v3` Mission-Brief Extensions (Humble-Compatible)

If adding the `v3` Mission Brief modules (`roxx_airmouse_A3_hardware_architecture_v3.pdf`) into this ROS 2 Humble tree:

```text
roxx_airmouse/ (v3 Additions for Humble)
├── docs/trl1/
│   └── references_v3.bib                               # [v3] 32 TRL 1 + 70 unique supplementary refs
├── hardware/calibration/
│   └── calib_health_preflight.py                       # [v3] Preflight calibration health gate
├── ros2_ws/src/
│   ├── roxx_drivers/
│   │   ├── roxx_arducopter_bridge/config/
│   │   │   └── apm_ekf3_fs_params.parm                 # [v3] FCU FS_BATT / FS_GCS / RC override params
│   │   └── roxx_gcs_bridge/                            # [v3] Local-RF bridge to Mission Planner GCS
│   │       ├── package.xml
│   │       ├── CMakeLists.txt
│   │       ├── src/gcs_bridge_node.cpp                 # Streams /map, pose, status, (X,Y)+GridBox
│   │       ├── scripts/video_stream_pub.py             # Live compressed camera stream over local RF
│   │       └── config/gcs_link.yaml
│   ├── layer1_state_estimation/roxx_gtsam_align/src/
│   │   └── temporal_offset_monitor.cpp                 # [v3] Camera-IMU temporal drift monitor (S11)
│   ├── layer3_survivor_detection/roxx_survivor_detector/
│   │   ├── scripts/
│   │   │   ├── train_human_mannequin.py                # [v3] Mixed human + mannequin training
│   │   │   └── verify_blob_quantization.py             # [v3] Myriad X quantization check (S51)
│   │   └── roxx_survivor_detector/
│   │       ├── grid_box_mapper.py                      # [v3] Snaps (X,Y) to arena grid box ID
│   │       └── bytetrack_cpu.py                        # [v3] Lightweight CPU tracking (S52)
│   └── layer6_nav_planning/roxx_mission_manager/roxx_watchdog_rs/src/
│       ├── failsafe_fsm.rs                             # [v3] 5-trigger FSM (Batt/C2/Geo/Abort/Recall)
│       └── cbf_margin_guard.rs                         # [v3] CBF corridor & geofence bounds (S65)
└── simulation/worlds/
    └── corridor_1m_15x15_maze.sdf                      # [v3] 15x15m grid, 1m corr, 2x2m rms, 8ft net (Fortress)
```

---

## 4. Quick Build & Environment Checklist (Ubuntu 22.04.5 + Humble + WSL2)

```bash
# 1. Source ROS 2 Humble + WSL2 DDS profile
source /opt/ros/humble/setup.bash
export ROS_LOCALHOST_ONLY=1
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI=file://$PWD/ros2_ws/src/roxx_bringup/config/cyclonedds_wsl2.xml

# 2. Core Humble APT dependencies on Ubuntu 22.04.5 LTS (Jammy)
sudo apt update && sudo apt install -y \
  ros-humble-rmw-cyclonedds-cpp \
  ros-humble-navigation2 ros-humble-nav2-bringup \
  ros-humble-cartographer-ros ros-humble-rtabmap-ros \
  ros-humble-robot-localization ros-humble-mavros ros-humble-mavros-extras \
  ros-humble-depthai-ros ros-humble-ros-gz \
  libgtsam-dev python3-colcon-common-extensions

# 3. Build workspace
cd ros2_ws
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release
```

### WSL2 Hardware Caveats (`6.18.58.1-microsoft-standard-WSL2`)
1. **Attaching Real Sensors (OAK-D Lite, RPLIDAR A1, FCU):** Run `tools/wsl2/usbipd_attach.ps1` from an **Administrator PowerShell** on Windows to forward USB devices into WSL2, then verify `/dev/ttyUSB0` (RPLIDAR) and `lsusb` (Luxonis OAK-D).
2. **OpenCV ArUco API in Jammy:** Ubuntu 22.04 ships **OpenCV 4.5.4**, where `cv::aruco::detectMarkers()` uses `cv::aruco::Dictionary` pointers (`Ptr<Dictionary>`) rather than OpenCV 4.7+ `ArucoDetector` class — keep `nested_aruco_pnp.cpp` and `aruco_origin_anchor.cpp` pinned to the OpenCV 4.5.4 API (or guard with `#if CV_VERSION_MINOR >= 7`).
3. **SITL vs Pi 5 Deployment:** Use `wsl2_sitl_mission.launch.py` on WSL2 (`uvc_or_sim_cam_node.py` + `optflow_sitl_bridge.cpp` + Gazebo Fortress) and `full_mission.launch.py` on Raspberry Pi 5 (`picam2_node.py` + `optflow_i2c_hal.c` + Myriad X `.blob`).
