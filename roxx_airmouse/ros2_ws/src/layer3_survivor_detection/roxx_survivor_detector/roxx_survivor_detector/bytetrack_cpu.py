"""[v3] Lightweight CPU ByteTrack-style ID tracker stub (S52) for Myriad X detections."""
import math

class SimpleIoUTracker:
    def __init__(self, dist_thresh_px: float = 80.0):
        self.next_id = 1
        self.tracks: dict[int, tuple[float, float]] = {}
        self.dist_thresh_px = dist_thresh_px

    def update(self, centers: list[tuple[float, float]]) -> list[int]:
        ids = []
        for cx, cy in centers:
            best_id, best_d = None, self.dist_thresh_px
            for tid, (tx, ty) in self.tracks.items():
                d = math.hypot(cx - tx, cy - ty)
                if d < best_d:
                    best_id, best_d = tid, d
            if best_id is None:
                best_id = self.next_id
                self.next_id += 1
            self.tracks[best_id] = (cx, cy)
            ids.append(best_id)
        return ids
