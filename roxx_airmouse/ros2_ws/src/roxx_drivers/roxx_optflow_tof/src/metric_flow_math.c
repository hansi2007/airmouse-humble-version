#include "optflow_i2c_hal.h"

void roxx_optflow_compute_metric_vel(
    const roxx_optflow_raw_t *raw, float dt_s, float gyro_x, float gyro_y,
    float focal_px, float *vx_mps, float *vy_mps) {
  if (!raw || !vx_mps || !vy_mps || dt_s <= 1e-4f || focal_px <= 1.0f) {
    if (vx_mps) *vx_mps = 0.0f;
    if (vy_mps) *vy_mps = 0.0f;
    return;
  }
  const float height_m = (float)raw->range_mm * 0.001f;
  const float flow_rate_x = ((float)raw->flow_dx / focal_px) / dt_s;
  const float flow_rate_y = ((float)raw->flow_dy / focal_px) / dt_s;
  *vx_mps = (flow_rate_x - gyro_y) * height_m;
  *vy_mps = (flow_rate_y + gyro_x) * height_m;
}
