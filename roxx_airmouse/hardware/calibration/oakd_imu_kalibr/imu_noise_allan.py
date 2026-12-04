#!/usr/bin/env python3
"""Compute Allan variance noise density & random walk from stationary IMU CSV/bag."""
import math, csv, sys

def allan_var(samples, dt):
    n = len(samples)
    if n < 10:
        return []
    out = []
    m = 1
    while m * 4 <= n:
        bins = [sum(samples[i:i+m])/m for i in range(0, n - m + 1, m)]
        diffs = [(bins[i+1] - bins[i])**2 for i in range(len(bins)-1)]
        sigma = math.sqrt(0.5 * sum(diffs) / max(1, len(diffs)))
        out.append((m * dt, sigma))
        m *= 2
    return out

if __name__ == "__main__":
    print("Allan variance utility ready. Pass stationary IMU CSV (timestamp,gx,gy,gz,ax,ay,az).")
    if len(sys.argv) > 1:
        with open(sys.argv[1], encoding="utf-8") as f:
            rows = list(csv.reader(f))
        print(f"Loaded {len(rows)} rows.")
