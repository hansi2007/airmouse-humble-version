#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"

// [HUMBLE/WSL2] SITL bridge symbol linked by optflow_tof_node when use_sitl_bridge:=true
void roxx_log_sitl_optflow_mode(const rclcpp::Logger & logger) {
  RCLCPP_INFO(logger, "[HUMBLE/WSL2] OptFlow+ToF running in SITL bridge mode (no /dev/i2c-* required).");
}
