#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "nav_msgs/msg/odometry.hpp"

class LidarOdomNode : public rclcpp::Node {
public:
  LidarOdomNode() : Node("lidar_odom_node") {
    pub_ = create_publisher<nav_msgs::msg::Odometry>("/lidar_odom/odom", 10);
    sub_ = create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", rclcpp::SensorDataQoS(),
      [this](const sensor_msgs::msg::LaserScan::SharedPtr scan) {
        nav_msgs::msg::Odometry odom;
        odom.header = scan->header;
        odom.header.frame_id = "odom";
        odom.child_frame_id = "base_link";
        pub_->publish(odom);
      });
  }
private:
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr pub_;
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LidarOdomNode>());
  rclcpp::shutdown();
  return 0;
}
