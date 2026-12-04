#!/usr/bin/env bash
set -euo pipefail
OUT="roxx_mission_$(date +%Y%m%d_%H%M%S)"
ros2 bag record -o "${OUT}" \
  /scan /odometry/filtered /mavros/vision_pose/pose /roxx/survivors/world_xy /roxx/mission/health /tf /tf_static
