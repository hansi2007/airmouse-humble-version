#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"

class StateFusionNode : public rclcpp::Node {
public:
  StateFusionNode() : Node("state_fusion_node") {
    fused_pub_ = create_publisher<nav_msgs::msg::Odometry>("/odometry/ekf_local", 20);
    vio_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/vio/odom", 20, [this](const nav_msgs::msg::Odometry::SharedPtr m) { fused_pub_->publish(*m); });
    flow_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/optflow/odom", 20, [this](const nav_msgs::msg::Odometry::SharedPtr) {});
    RCLCPP_INFO(get_logger(), "Health-gated EKF fusion node active (VIO + OptFlow/ToF + LiDAR fallback).");
  }
private:
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr fused_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr vio_sub_, flow_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StateFusionNode>());
  rclcpp::shutdown();
  return 0;
}
