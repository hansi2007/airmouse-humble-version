#!/usr/bin/env bash
# ==============================================================================
# ROXX AirMouse — HVE Core + RPI Loop Bootstrapper for Ubuntu 22.04 / ROS 2 Humble / WSL2
# Target workspace: /home/techy_shashi/airmouse_ws_new (or current directory)
# ==============================================================================
set -euo pipefail

WS_DIR="${1:-/home/techy_shashi/airmouse_ws_new}"
ROOT_REPO="${WS_DIR}/roxx_airmouse"

echo "[1/4] Target workspace: ${WS_DIR}"
mkdir -p "${WS_DIR}"
cd "${WS_DIR}"

if [[ ! -f "${WS_DIR}/dir.md" ]]; then
  echo "WARN: ${WS_DIR}/dir.md not found yet. Place your dir.md here before running /rpi-research."
else
  echo "OK: Found ${WS_DIR}/dir.md"
fi

echo "[2/4] Creating HVE Core .copilot-tracking/ and .github/ scaffolding..."
mkdir -p \
  "${WS_DIR}/.copilot-tracking/research" \
  "${WS_DIR}/.copilot-tracking/plans" \
  "${WS_DIR}/.copilot-tracking/changes" \
  "${WS_DIR}/.copilot-tracking/reviews/plans" \
  "${WS_DIR}/.copilot-tracking/reviews/logs" \
  "${WS_DIR}/.github/instructions" \
  "${WS_DIR}/.github/agents" \
  "${WS_DIR}/.github/prompts" \
  "${WS_DIR}/.github/skills/airmouse-humble-build"

if [[ ! -f "${WS_DIR}/.github/copilot-instructions.md" ]]; then
cat << 'EOF' > "${WS_DIR}/.github/copilot-instructions.md"
# ROXX AirMouse — Workspace Instructions for HVE / RPI Agents

## Authoritative Blueprint
- Read `dir.md` in the workspace root before creating or modifying any package, node, or interface.
- Keep `roxx_airmouse/` aligned with `dir.md` (NIDAR Track 1 GNSS-Denied Indoor SAR Quadrotor).

## Locked Target Environment
- **OS:** Ubuntu 22.04.5 LTS (Jammy)
- **ROS Distro:** ROS 2 Humble Hawksbill (`ros-humble-*`, Python 3.10, GCC 11.4, CMake 3.22)
- **Dev Kernel:** WSL2 (`Linux 6.18.58.1-microsoft-standard-WSL2`), using `ROS_LOCALHOST_ONLY=1` and `rmw_cyclonedds_cpp`
- **Simulator:** Gazebo Fortress (`ros-humble-ros-gz`, SDF 1.8) + ArduCopter SITL
- **Autopilot:** **ArduPilot / ArduCopter EKF3** via `mavros` (NEVER PX4)
- **Onboard Stack:** Raspberry Pi 5 + OAK-D Lite (Myriad X VPU) + RPLIDAR A1 + OptFlow + ToF + Downward Pi Cam

## Engineering Guardrails
1. **No fabricated measurements:** Do not hardcode unverified sensor Hz, latency, or accuracy; mark unmeasured hardware values `TBD – MEASURE`.
2. **ROS 2 Humble APIs only:**
   - Use BehaviorTree.CPP **v3.8** (`BTCPP_format="3"`) XML syntax in `behavior_trees/*.xml`.
   - Use **OpenCV 4.5.4** ArUco API (`cv::aruco::detectMarkers` / `Ptr<Dictionary>`), guarded if compiled on newer OpenCV.
   - Use `ros_gz_sim` / `ros_gz_bridge` (Gazebo Fortress), not Gazebo Harmonic.
3. **WSL2 vs Raspberry Pi 5 separation:** Guard Pi-only hardware (`Picamera2` CSI-2, `/dev/i2c-*`) with SITL/UVC fallbacks so `colcon build` and SITL run on `x86_64` WSL2.
4. **RPI Discipline:** Update `.copilot-tracking/` artifacts truthfully; check off tasks only after `colcon build`, `colcon test`, or linter verification passes.
EOF
fi

if [[ ! -f "${WS_DIR}/.github/instructions/ros2-humble-cpp.instructions.md" ]]; then
cat << 'EOF' > "${WS_DIR}/.github/instructions/ros2-humble-cpp.instructions.md"
---
description: 'ROS 2 Humble C++17 node, Nav2 plugin, and OpenCV 4.5.4 standards for roxx_airmouse'
applyTo: '**/roxx_airmouse/ros2_ws/src/**/*.{cpp,hpp}'
---
# ROS 2 Humble C++ Standards
- Target C++17 (`set(CMAKE_CXX_STANDARD 17)`) on GCC 11.4 (Ubuntu 22.04.5).
- Use `rclcpp::Node` with `rclcpp::SensorDataQoS()` for camera, depth, IMU, and `/scan` topics.
- For `nav2_core::GlobalPlanner` plugins (`corridor_astar_plugin.cpp`), use ROS 2 Humble `nav2_core` / `tf2_ros` headers.
- For OpenCV ArUco (`nested_aruco_pnp.cpp`, `aruco_origin_anchor.cpp`), support OpenCV 4.5.4 (`cv::aruco::detectMarkers`).
- Never use PX4 messages; interface with ArduCopter via `mavros_msgs` and `geometry_msgs/PoseStamped` (`/mavros/vision_pose/pose`).
EOF
fi

if [[ ! -f "${WS_DIR}/.github/instructions/ros2-humble-python.instructions.md" ]]; then
cat << 'EOF' > "${WS_DIR}/.github/instructions/ros2-humble-python.instructions.md"
---
description: 'ROS 2 Humble Python 3.10 launch, vision projection, and mission scripts for roxx_airmouse'
applyTo: '**/roxx_airmouse/**/*.py'
---
# ROS 2 Humble Python 3.10 Standards
- Target Python 3.10 compatibility (avoid Python 3.11+ only syntax such as `Self` or `tomllib`).
- Use `ament_python` (`setup.py`, `setup.cfg`, `package.xml` format 3) for pure Python ROS 2 packages.
- Guard `picamera2` imports so nodes run cleanly in WSL2 SITL (`uvc_or_sim_cam_node.py` fallback).
- Anchor all world `(X, Y)` survivor projections to ArUco `(0, 0, 0)` using `oakd_intrinsics.yaml` (`K^-1 * [u,v,1]^T * d`).
EOF
fi

echo "[3/4] Creating non-destructive roxx_airmouse/ skeleton directories..."
mkdir -p \
  "${ROOT_REPO}/docs/trl1" \
  "${ROOT_REPO}/docs/trl2_architecture" \
  "${ROOT_REPO}/docs/validation_plans" \
  "${ROOT_REPO}/hardware/bom" \
  "${ROOT_REPO}/hardware/urdf" \
  "${ROOT_REPO}/hardware/calibration/oakd_intrinsics" \
  "${ROOT_REPO}/hardware/calibration/oakd_imu_kalibr" \
  "${ROOT_REPO}/hardware/calibration/oakd_rplidar_extrinsics" \
  "${ROOT_REPO}/hardware/calibration/downward_cam_intrinsics" \
  "${ROOT_REPO}/ros2_ws/src/roxx_bringup/launch" \
  "${ROOT_REPO}/ros2_ws/src/roxx_bringup/config" \
  "${ROOT_REPO}/ros2_ws/src/roxx_interfaces/msg" \
  "${ROOT_REPO}/ros2_ws/src/roxx_interfaces/srv" \
  "${ROOT_REPO}/ros2_ws/src/roxx_interfaces/action" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_arducopter_bridge/src" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_arducopter_bridge/config" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_oakd_driver/src" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_oakd_driver/config" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_rplidar_driver/src" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_rplidar_driver/config" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_optflow_tof/src" \
  "${ROOT_REPO}/ros2_ws/src/roxx_drivers/roxx_downward_cam/roxx_downward_cam" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_vio/include/roxx_vio" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_vio/src" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_vio/config" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_lidar_odom/src" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_state_fusion/src" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_state_fusion/config" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_gtsam_align/include/roxx_gtsam_align" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_gtsam_align/src" \
  "${ROOT_REPO}/ros2_ws/src/layer1_state_estimation/roxx_gtsam_align/config" \
  "${ROOT_REPO}/ros2_ws/src/layer2_mapping/roxx_cartographer/src" \
  "${ROOT_REPO}/ros2_ws/src/layer2_mapping/roxx_cartographer/config" \
  "${ROOT_REPO}/ros2_ws/src/layer2_mapping/roxx_rtabmap/src" \
  "${ROOT_REPO}/ros2_ws/src/layer2_mapping/roxx_rtabmap/config" \
  "${ROOT_REPO}/ros2_ws/src/layer3_survivor_detection/models" \
  "${ROOT_REPO}/ros2_ws/src/layer3_survivor_detection/roxx_survivor_detector/scripts" \
  "${ROOT_REPO}/ros2_ws/src/layer3_survivor_detection/roxx_survivor_detector/src" \
  "${ROOT_REPO}/ros2_ws/src/layer3_survivor_detection/roxx_survivor_detector/roxx_survivor_detector" \
  "${ROOT_REPO}/ros2_ws/src/layer4_exploration/roxx_frontier_planner/include/roxx_frontier_planner" \
  "${ROOT_REPO}/ros2_ws/src/layer4_exploration/roxx_frontier_planner/src" \
  "${ROOT_REPO}/ros2_ws/src/layer4_exploration/roxx_frontier_planner/config" \
  "${ROOT_REPO}/ros2_ws/src/layer4_exploration/roxx_nbv_3d/src" \
  "${ROOT_REPO}/ros2_ws/src/layer5_precision_landing/markers" \
  "${ROOT_REPO}/ros2_ws/src/layer5_precision_landing/roxx_marker_detector/src" \
  "${ROOT_REPO}/ros2_ws/src/layer5_precision_landing/roxx_marker_detector/config" \
  "${ROOT_REPO}/ros2_ws/src/layer5_precision_landing/roxx_landing_ctrl/roxx_landing_ctrl" \
  "${ROOT_REPO}/ros2_ws/src/layer6_nav_planning/roxx_nav2_config/src" \
  "${ROOT_REPO}/ros2_ws/src/layer6_nav_planning/roxx_nav2_config/config" \
  "${ROOT_REPO}/ros2_ws/src/layer6_nav_planning/behavior_trees" \
  "${ROOT_REPO}/ros2_ws/src/layer6_nav_planning/roxx_mission_manager/roxx_mission_manager" \
  "${ROOT_REPO}/ros2_ws/src/layer6_nav_planning/roxx_mission_manager/roxx_watchdog_rs/src" \
  "${ROOT_REPO}/simulation/worlds" \
  "${ROOT_REPO}/simulation/models/roxx_quad" \
  "${ROOT_REPO}/simulation/models/survivor_mannequin" \
  "${ROOT_REPO}/simulation/config" \
  "${ROOT_REPO}/simulation/launch" \
  "${ROOT_REPO}/tools/wsl2" \
  "${ROOT_REPO}/tools/benchmarks" \
  "${ROOT_REPO}/tools/bag_scripts" \
  "${ROOT_REPO}/tools/flight_checklists"

echo "[4/4] Done! Open ${WS_DIR} in VS Code (Remote-WSL) and run HVE Core RPI Agent."
EOF