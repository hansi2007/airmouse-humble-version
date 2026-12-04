#ifndef ROXX_OPTFLOW_I2C_HAL_H
#define ROXX_OPTFLOW_I2C_HAL_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
  int16_t flow_dx;
  int16_t flow_dy;
  uint16_t range_mm;
  uint8_t quality;
} roxx_optflow_raw_t;

int roxx_optflow_i2c_open(const char *i2c_dev, uint8_t addr);
int roxx_optflow_i2c_read(int fd, roxx_optflow_raw_t *out);
void roxx_optflow_compute_metric_vel(
    const roxx_optflow_raw_t *raw, float dt_s, float gyro_x, float gyro_y,
    float focal_px, float *vx_mps, float *vy_mps);
#ifdef __cplusplus
}
#endif
#endif
