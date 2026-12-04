#!/usr/bin/env python3
"""[NEW] Evaluate detected human (X,Y) world error against ground-truth survivor coords."""
import math
def pair_error(pred, gt):
    return math.hypot(pred[0] - gt[0], pred[1] - gt[1])
if __name__ == "__main__":
    print("Human (X,Y) error evaluator ready. Sample error (m):", round(pair_error((4.2, 3.1), (4.0, 3.0)), 3))
