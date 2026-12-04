#!/usr/bin/env python3
"""Export YOLOv6n ONNX model to OAK-D Lite Myriad X .blob (6 SHAVEs)."""
import argparse
def main():
    p = argparse.ArgumentParser()
    p.add_argument("--onnx", default="../models/yolov6n_survivor.onnx")
    p.add_argument("--shaves", type=int, default=6)
    args = p.parse_args()
    print(f"Use blobconverter.from_onnx(model='{args.onnx}', shaves={args.shaves}, data_type='FP16') to generate .blob.")
if __name__ == "__main__":
    main()
