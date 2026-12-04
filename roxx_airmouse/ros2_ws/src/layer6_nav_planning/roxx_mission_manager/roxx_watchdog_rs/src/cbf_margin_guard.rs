pub struct ArenaBounds {
    pub max_x_m: f64,
    pub max_y_m: f64,
    pub ceiling_z_m: f64, // 8 ft = 2.4384 m
    pub min_wall_clearance_m: f64,
}

impl Default for ArenaBounds {
    fn default() -> Self {
        Self { max_x_m: 15.0, max_y_m: 15.0, ceiling_z_m: 2.4384, min_wall_clearance_m: 0.30 }
    }
}

pub fn clamp_velocity_cbf(x: f64, y: f64, z: f64, vx: f64, vy: f64, vz: f64, b: &ArenaBounds) -> (f64, f64, f64) {
    let mut cvx = vx;
    let mut cvy = vy;
    let mut cvz = vz;
    if x >= b.max_x_m - b.min_wall_clearance_m && cvx > 0.0 { cvx = 0.0; }
    if x <= b.min_wall_clearance_m && cvx < 0.0 { cvx = 0.0; }
    if y >= b.max_y_m - b.min_wall_clearance_m && cvy > 0.0 { cvy = 0.0; }
    if y <= b.min_wall_clearance_m && cvy < 0.0 { cvy = 0.0; }
    if z >= b.ceiling_z_m - 0.20 && cvz > 0.0 { cvz = 0.0; }
    (cvx, cvy, cvz)
}
