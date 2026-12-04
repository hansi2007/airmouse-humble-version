#!/usr/bin/env bash
set -euo pipefail
echo "[ROXX SITL] Launch Gazebo Fortress (SDF 1.8) + ArduCopter SITL (ensure ardupilot_gazebo is built)."
echo "ign gazebo -r $(cd "$(dirname "$0")/.." && pwd)/worlds/corridor_1m_15x15_maze.sdf"
