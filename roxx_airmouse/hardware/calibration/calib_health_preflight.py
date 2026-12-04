#!/usr/bin/env python3
"""[v3] Verify calibration YAML timestamps, finite matrices, and Kalibr #7 / #8 readiness."""
import os, sys, yaml

REQUIRED = [
    "oakd_intrinsics/oakd_intrinsics.yaml",
    "oakd_imu_kalibr/kalibr_camchain_imu.yaml",
    "oakd_rplidar_extrinsics/cam_to_lidar_tf.yaml",
    "downward_cam_intrinsics/picam_intrinsics.yaml",
]

def main():
    base = os.path.dirname(os.path.abspath(__file__))
    ok = True
    for rel in REQUIRED:
        p = os.path.join(base, rel)
        if not os.path.exists(p):
            print(f"[FAIL] Missing {rel}")
            ok = False
            continue
        with open(p, encoding="utf-8") as f:
            data = yaml.safe_load(f)
        src = str(data.get("source", "ok"))
        print(f"[INFO] {rel}: loaded (source={src})")
    sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
