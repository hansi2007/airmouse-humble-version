#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
extern "C" {
#include "rplidar_serial.h"
}

class RplidarNode : public rclcpp::Node {
public:
  RplidarNode() : Node("rplidar_node") {
    auto port = declare_parameter<std::string>("serial_port", "/dev/ttyUSB0");
    scan_pub_ = create_publisher<sensor_msgs::msg::LaserScan>("/scan", rclcpp::SensorDataQoS());
    if (roxx_rplidar_open(&ctx_, port.c_str(), 115200) != 0) {
      RCLCPP_WARN(get_logger(), "RPLIDAR port %s not opened (expected in SITL/WSL2 without usbipd).", port.c_str());
    }
  }
  ~RplidarNode() override { roxx_rplidar_close(&ctx_); }
private:
  roxx_rplidar_ctx_t ctx_{-1, 115200};
  rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr scan_pub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RplidarNode>());
  rclcpp::shutdown();
  return 0;
}
