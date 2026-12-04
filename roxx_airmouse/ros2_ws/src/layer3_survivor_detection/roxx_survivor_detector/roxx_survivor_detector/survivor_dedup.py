"""Spatial Non-Maximum Suppression (NMS) in world (X,Y) frame (max 6 survivors)."""
import math

class SurvivorSpatialDedup:
    def __init__(self, merge_radius_m: float = 0.85, max_survivors: int = 6):
        self.merge_radius_m = merge_radius_m
        self.max_survivors = max_survivors
        self.confirmed: list[dict] = []

    def add_observation(self, x: float, y: float, conf: float, grid_box: str) -> tuple[bool, int]:
        for idx, s in enumerate(self.confirmed):
            if math.hypot(s["x"] - x, s["y"] - y) <= self.merge_radius_m:
                if conf > s["conf"]:
                    s.update({"x": x, "y": y, "conf": conf, "grid_box": grid_box})
                return False, idx + 1
        if len(self.confirmed) >= self.max_survivors:
            return False, -1
        self.confirmed.append({"x": x, "y": y, "conf": conf, "grid_box": grid_box})
        return True, len(self.confirmed)
