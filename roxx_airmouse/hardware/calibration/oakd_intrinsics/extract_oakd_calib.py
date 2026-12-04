#!/usr/bin/env python3
"""Extract OAK-D Lite factory EEPROM K, D, and stereo baseline into oakd_intrinsics.yaml."""
import argparse
import yaml

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", default="oakd_intrinsics.yaml")
    parser.add_argument("--width", type=int, default=640)
    parser.add_argument("--height", type=int, default=480)
    args = parser.parse_args()
    try:
        import depthai as dai
        with dai.Device() as dev:
            calib = dev.readCalibration()
            k = calib.getCameraIntrinsics(dai.CameraBoardSocket.CAM_A, args.width, args.height)
            d = calib.getDistortionCoefficients(dai.CameraBoardSocket.CAM_A)
            baseline_cm = calib.getBaselineDistance()
            data = {
                "image_width": args.width,
                "image_height": args.height,
                "camera_matrix": {"rows": 3, "cols": 3, "data": [v for row in k for v in row]},
                "distortion_coefficients": {"rows": 1, "cols": len(d), "data": list(d)},
                "stereo_baseline_m": float(baseline_cm) / 100.0,
                "source": "oakd_eeprom",
            }
    except Exception as exc:
        print(f"[WARN] DepthAI hardware unavailable ({exc}); writing placeholder TBD intrinsics.")
        data = {
            "image_width": args.width,
            "image_height": args.height,
            "camera_matrix": {"rows": 3, "cols": 3, "data": [525.0, 0.0, 320.0, 0.0, 525.0, 240.0, 0.0, 0.0, 1.0]},
            "distortion_coefficients": {"rows": 1, "cols": 5, "data": [0.0, 0.0, 0.0, 0.0, 0.0]},
            "stereo_baseline_m": 0.075,
            "source": "TBD_CALIBRATE_ON_HW",
        }
    with open(args.out, "w", encoding="utf-8") as f:
        yaml.safe_dump(data, f, sort_keys=False)
    print(f"Saved {args.out}")

if __name__ == "__main__":
    main()
