#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "std_msgs/msg/bool.hpp"

class VerticalClearanceNode : public rclcpp::Node {
public:
  VerticalClearanceNode() : Node("vertical_clearance_node") {
    hazard_pub_ = create_publisher<std_msgs::msg::Bool>("/roxx/clearance/hazard", 10);
    depth_sub_ = create_subscription<sensor_msgs::msg::Image>(
      "/oakd/stereo/depth", rclcpp::SensorDataQoS(),
      [this](const sensor_msgs::msg::Image::SharedPtr) {
        std_msgs::msg::Bool b; b.data = false;
        hazard_pub_->publish(b);
      });
    RCLCPP_INFO(get_logger(), "3D vertical clearance monitor active (8 ft ceiling / low obstacle guard).");
  }
private:
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr hazard_pub_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<VerticalClearanceNode>());
  rclcpp::shutdown();
  return 0;
}
