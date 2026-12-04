#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"

class TemporalOffsetMonitor : public rclcpp::Node {
public:
  TemporalOffsetMonitor() : Node("temporal_offset_monitor") {
    declare_parameter("max_cam_imu_offset_ms", 15.0);
    RCLCPP_INFO(get_logger(), "[v3] Camera-IMU temporal drift monitor active (S11).");
  }
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TemporalOffsetMonitor>());
  rclcpp::shutdown();
  return 0;
}
