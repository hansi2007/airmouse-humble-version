#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "sensor_msgs/msg/range.hpp"
extern "C" {
#include "optflow_i2c_hal.h"
}
void roxx_log_sitl_optflow_mode(const rclcpp::Logger & logger);

class OptFlowTofNode : public rclcpp::Node {
public:
  OptFlowTofNode() : Node("optflow_tof_node") {
    bool sitl = declare_parameter("use_sitl_bridge", true);
    odom_pub_ = create_publisher<nav_msgs::msg::Odometry>("/optflow/odom", rclcpp::SensorDataQoS());
    range_pub_ = create_publisher<sensor_msgs::msg::Range>("/tof/range", rclcpp::SensorDataQoS());
    if (sitl) {
      roxx_log_sitl_optflow_mode(get_logger());
    } else {
      i2c_fd_ = roxx_optflow_i2c_open("/dev/i2c-1", 0x42);
      if (i2c_fd_ < 0) RCLCPP_WARN(get_logger(), "Could not open /dev/i2c-1 for OptFlow+ToF.");
    }
  }
private:
  int i2c_fd_{-1};
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Range>::SharedPtr range_pub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<OptFlowTofNode>());
  rclcpp::shutdown();
  return 0;
}
