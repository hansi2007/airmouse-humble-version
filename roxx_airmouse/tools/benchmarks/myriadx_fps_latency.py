#!/usr/bin/env python3
"""Benchmark OAK-D Lite Myriad X VPU inference FPS & pipeline latency (TBD-MEASURE)."""
import time
if __name__ == "__main__":
    t0 = time.monotonic()
    time.sleep(0.01)
    print(f"Benchmark harness ready (host timer overhead {(time.monotonic()-t0)*1e3:.2f} ms).")
