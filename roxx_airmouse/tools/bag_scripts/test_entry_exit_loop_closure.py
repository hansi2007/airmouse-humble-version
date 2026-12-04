#!/usr/bin/env python3
"""[v3] Compute end-of-mission ArUco (0,0,0) return loop-closure residual."""
import math
def loop_residual(end_xyz):
    return math.sqrt(sum(c*c for c in end_xyz))
if __name__ == "__main__":
    print("Loop-closure residual check ready.")
