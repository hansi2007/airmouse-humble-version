#!/usr/bin/env python3
"""Evaluate Absolute Trajectory Error (ATE) & Relative Pose Error (RPE) vs ground truth."""
import math
def rmse(errs):
    return math.sqrt(sum(e*e for e in errs) / max(1, len(errs)))
if __name__ == "__main__":
    print("ATE/RPE evaluator ready. Sample RMSE:", rmse([0.05, 0.04, 0.06]))
