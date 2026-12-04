#!/usr/bin/env bash
if [[ ! -r /opt/ros/humble/setup.bash ]]; then
  echo "ROS 2 Humble setup not found at /opt/ros/humble/setup.bash." >&2
  return 1 2>/dev/null || exit 1
fi

source /opt/ros/humble/setup.bash
export ROS_LOCALHOST_ONLY=1
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export QT_X11_NO_MITSHM=1
export LIBGL_ALWAYS_SOFTWARE=0
SCRIPT_ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd -P)"
CYCLONEDDS_CONFIG="${SCRIPT_ROOT}/ros2_ws/src/roxx_bringup/config/cyclonedds_wsl2.xml"
if [[ ! -r "${CYCLONEDDS_CONFIG}" ]]; then
  echo "CycloneDDS configuration not found: ${CYCLONEDDS_CONFIG}" >&2
  return 1 2>/dev/null || exit 1
fi
export CYCLONEDDS_URI="file://${CYCLONEDDS_CONFIG}"
echo "[ROXX WSL2] ROS 2 Humble env active (ROS_LOCALHOST_ONLY=1, CycloneDDS)."
