#include "optflow_i2c_hal.h"
#include <fcntl.h>
#include <unistd.h>

int roxx_optflow_i2c_open(const char *i2c_dev, uint8_t addr) {
  (void)addr;
  if (!i2c_dev) return -1;
  return open(i2c_dev, O_RDONLY);
}

int roxx_optflow_i2c_read(int fd, roxx_optflow_raw_t *out) {
  if (fd < 0 || !out) return -1;
  uint8_t buf[7] = {0};
  ssize_t n = read(fd, buf, sizeof(buf));
  if (n < 7) return -2;
  out->flow_dx = (int16_t)((buf[1] << 8) | buf[0]);
  out->flow_dy = (int16_t)((buf[3] << 8) | buf[2]);
  out->range_mm = (uint16_t)((buf[5] << 8) | buf[4]);
  out->quality = buf[6];
  return 0;
}
