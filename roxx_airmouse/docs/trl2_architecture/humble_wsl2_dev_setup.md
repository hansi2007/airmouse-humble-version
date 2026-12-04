# Ubuntu 22.04.5 LTS + ROS 2 Humble + WSL2 Setup Guide

1. Install Humble dependencies via `./tools/wsl2/install_humble_deps.sh`.
2. Source `.env.humble_wsl2` (`ROS_LOCALHOST_ONLY=1`, `rmw_cyclonedds_cpp`).
3. For real USB hardware on Windows WSL2 (`6.18.58.1-microsoft-standard-WSL2`), run `tools/wsl2/usbipd_attach.ps1` as Administrator in PowerShell.
4. For SITL without physical sensors, launch `ros2 launch roxx_bringup wsl2_sitl_mission.launch.py`.
