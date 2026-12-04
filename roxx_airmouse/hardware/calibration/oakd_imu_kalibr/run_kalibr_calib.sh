#!/usr/bin/env bash
set -euo pipefail
BAG_PATH="${1:-oakd_imu_calib.bag}"
echo "[Kalibr #7] Running camera-IMU calibration on ${BAG_PATH} (requires kalibr container on Jammy/WSL2)"
echo "kalibr_calibrate_imu_camera --target ../aprilgrid_target.yaml --cam camchain.yaml --imu imu.yaml --bag ${BAG_PATH}"
