#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "roxx_interfaces/msg/landing_target_pose.hpp"

bool detectNestedMarkerOffset(double & dx_m, double & dy_m);

class MarkerDetectorNode : public rclcpp::Node {
public:
  MarkerDetectorNode() : Node("marker_detector_node") {
    pose_pub_ = create_publisher<roxx_interfaces::msg::LandingTargetPose>("/roxx/landing/target_pose", 10);
    img_sub_ = create_subscription<sensor_msgs::msg::Image>(
      "/downward_cam/image_raw", rclcpp::SensorDataQoS(),
      [this](const sensor_msgs::msg::Image::SharedPtr msg) {
        double dx = 0.0, dy = 0.0;
        bool locked = detectNestedMarkerOffset(dx, dy);
        roxx_interfaces::msg::LandingTargetPose out;
        out.header = msg->header;
        out.marker_id = 0;
        out.locked = locked;
        out.lateral_error_x_m = dx;
        out.lateral_error_y_m = dy;
        pose_pub_->publish(out);
      });
  }
private:
  rclcpp::Publisher<roxx_interfaces::msg::LandingTargetPose>::SharedPtr pose_pub_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr img_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MarkerDetectorNode>());
  rclcpp::shutdown();
  return 0;
}
