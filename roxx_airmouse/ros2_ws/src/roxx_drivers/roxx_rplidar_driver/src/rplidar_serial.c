#include "rplidar_serial.h"
#include <fcntl.h>
#include <unistd.h>

int roxx_rplidar_open(roxx_rplidar_ctx_t *ctx, const char *dev_path, uint32_t baud) {
  if (!ctx || !dev_path) return -1;
  ctx->baudrate = baud;
  ctx->fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
  return (ctx->fd >= 0) ? 0 : -2;
}

void roxx_rplidar_close(roxx_rplidar_ctx_t *ctx) {
  if (ctx && ctx->fd >= 0) {
    close(ctx->fd);
    ctx->fd = -1;
  }
}
