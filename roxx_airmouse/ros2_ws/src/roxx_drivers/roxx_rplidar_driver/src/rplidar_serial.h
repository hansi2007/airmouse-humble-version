#ifndef ROXX_RPLIDAR_SERIAL_H
#define ROXX_RPLIDAR_SERIAL_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
  int fd;
  uint32_t baudrate;
} roxx_rplidar_ctx_t;

int roxx_rplidar_open(roxx_rplidar_ctx_t *ctx, const char *dev_path, uint32_t baud);
void roxx_rplidar_close(roxx_rplidar_ctx_t *ctx);
#ifdef __cplusplus
}
#endif
#endif
