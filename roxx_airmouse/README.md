# ROXX — NIDAR AirMouse (Track 1) Autonomous Indoor SAR Stack

**Target Stack:** Ubuntu 22.04.5 LTS (Jammy) · ROS 2 Humble · ArduCopter (EKF3) · Raspberry Pi 5 · OAK-D Lite (Myriad X VPU) · RPLIDAR A1 · Optical Flow + ToF · Downward Pi Camera.

## Key Capabilities
1. **ArUco `(0, 0, 0)` World Anchor:** Nested ArUco exit/launch pad fixes world frame origin at takeoff and closes entry/exit loop on return.
2. **VIO + Depth + GTSAM iSAM2 Alignment:** Fuses OAK-D stereo VIO, OptFlow/ToF fallback, and 2D ICP with ArUco `(0, 0, 0)` prior factors; feeds `/mavros/vision_pose/pose` (`30+ Hz` design target) to ArduCopter EKF3.
3. **OAK-D Camera-Param Human `(X, Y)` Localization:** Projects Myriad X YOLOv6n bounding boxes via `P_world = T_world_cam * K^-1 * [u, v, 1]^T * d`, deduplicates in world `(X, Y)`, and maps onto 15x15 m arena grid boxes.
4. The workspace includes WSL2 UVC/SITL fallbacks and guarded Pi 5 CSI-2 (`picamera2`) and `/dev/i2c-*` hardware paths. A complete Gazebo and ArduCopter SITL run still requires the external ArduPilot SITL and Gazebo integration; the current launch helpers do not start those processes.

## Engineering Notice
- Sensor rates, E2E latency, Pi 5 thermal soak, and 30-min sortie endurance on physical ROXX hardware remain **`TBD – MEASURE`** until verified on hardware.
- Camera and camera-to-LiDAR calibration files contain placeholders; do not use them for hardware flight until measured calibration data replaces them.
- Neural network `.onnx`/`.blob` files under `layer3_survivor_detection/models/` require training and Myriad X `blobconverter` compilation before hardware flight.

## Quick Build (Ubuntu 22.04.5 + ROS 2 Humble + WSL2)

Run the installer to check the platform and configuration, install the declared
dependencies, build the ROS workspace, and check the Rust watchdog:

```bash
./tools/wsl2/install_humble_deps.sh
source .env.humble_wsl2
```

Use the read-only preflight to check the environment without installing
packages or building:

```bash
./tools/wsl2/install_humble_deps.sh --check-only
```
