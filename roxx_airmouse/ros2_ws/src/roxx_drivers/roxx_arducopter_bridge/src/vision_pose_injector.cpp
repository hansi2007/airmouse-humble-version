#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "nav_msgs/msg/odometry.hpp"

class VisionPoseInjector : public rclcpp::Node {
public:
  VisionPoseInjector() : Node("vision_pose_injector") {
    vision_pub_ = create_publisher<geometry_msgs::msg::PoseStamped>("/mavros/vision_pose/pose", 10);
    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/odometry/filtered", 20,
      [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
        geometry_msgs::msg::PoseStamped p;
        p.header = msg->header;
        p.header.frame_id = "world";
        p.pose = msg->pose.pose;
        vision_pub_->publish(p);
      });
    RCLCPP_INFO(get_logger(), "VisionPoseInjector active -> /mavros/vision_pose/pose (30+ Hz design target).");
  }
private:
  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr vision_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<VisionPoseInjector>());
  rclcpp::shutdown();
  return 0;
}
