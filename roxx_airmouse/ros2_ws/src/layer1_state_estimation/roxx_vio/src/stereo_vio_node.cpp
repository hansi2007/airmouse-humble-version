#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "roxx_vio/imu_feature_predictor.hpp"

class StereoVioNode : public rclcpp::Node {
public:
  StereoVioNode() : Node("stereo_vio_node") {
    vio_pub_ = create_publisher<nav_msgs::msg::Odometry>("/vio/odom", 20);
    imu_sub_ = create_subscription<sensor_msgs::msg::Imu>(
      "/oakd/imu/data", rclcpp::SensorDataQoS(),
      [this](const sensor_msgs::msg::Imu::SharedPtr msg) {
        predictor_.integrateGyro(msg->angular_velocity.x, msg->angular_velocity.y, msg->angular_velocity.z, 0.005);
      });
    RCLCPP_INFO(get_logger(), "OAK-D Stereo VIO node ready (Paper #27 IMU feature prediction).");
  }
private:
  roxx_vio::ImuFeaturePredictor predictor_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr vio_pub_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StereoVioNode>());
  rclcpp::shutdown();
  return 0;
}
