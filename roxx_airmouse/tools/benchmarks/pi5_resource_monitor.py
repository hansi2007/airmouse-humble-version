#!/usr/bin/env python3
import csv, time
def sample_cpu_temp():
    try:
        with open("/sys/class/thermal/thermal_zone0/temp", encoding="utf-8") as f:
            return float(f.read().strip()) / 1000.0
    except Exception:
        return -1.0
if __name__ == "__main__":
    print(f"Temp C: {sample_cpu_temp():.1f} (run loop on Pi 5 for 30-min thermal soak)")
