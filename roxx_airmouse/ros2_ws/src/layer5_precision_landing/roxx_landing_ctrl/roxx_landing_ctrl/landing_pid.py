"""Lateral XY alignment PID + smooth descent law for 2x2 ft exit pad."""
def compute_landing_cmd(err_x: float, err_y: float, alt_m: float, kp: float = 0.8, max_v: float = 0.35):
    vx = max(-max_v, min(max_v, kp * err_x))
    vy = max(-max_v, min(max_v, kp * err_y))
    vz = -0.25 if (abs(err_x) < 0.15 and abs(err_y) < 0.15) else 0.0
    if alt_m < 0.20:
        vz = -0.15
    return vx, vy, vz
