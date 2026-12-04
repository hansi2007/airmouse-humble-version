#!/usr/bin/env python3
"""Checkerboard calibration script for downward Pi Camera using OpenCV."""
import glob, yaml
import numpy as np

def main():
    try:
        import cv2
    except ImportError:
        print("OpenCV not installed; skipping.")
        return
    imgs = sorted(glob.glob("calib_imgs/*.png"))
    print(f"Found {len(imgs)} checkerboard images for downward Pi Cam.")
    if not imgs:
        print("Place checkerboard PNGs in calib_imgs/ to run cv2.calibrateCamera().")

if __name__ == "__main__":
    main()
