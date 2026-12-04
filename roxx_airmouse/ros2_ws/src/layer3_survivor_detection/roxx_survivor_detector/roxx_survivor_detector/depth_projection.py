"""Projects 2D bounding-box center + aligned depth into camera-frame 3D point."""
def project_pixel_to_cam3d(u: float, v: float, depth_m: float, intr: dict) -> tuple[float, float, float]:
    x_cam = ((u - intr["cx"]) / intr["fx"]) * depth_m
    y_cam = ((v - intr["cy"]) / intr["fy"]) * depth_m
    return (x_cam, y_cam, depth_m)
