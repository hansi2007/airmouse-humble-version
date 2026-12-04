#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/camera_info.hpp"

using namespace std::chrono_literals;

class OakdPipelineNode : public rclcpp::Node {
public:
  OakdPipelineNode() : Node("oakd_pipeline_node") {
    declare_parameter("use_sim_time", false);
    rgb_pub_ = create_publisher<sensor_msgs::msg::Image>("/oakd/rgb/image_raw", rclcpp::SensorDataQoS());
    depth_pub_ = create_publisher<sensor_msgs::msg::Image>("/oakd/stereo/depth", rclcpp::SensorDataQoS());
    info_pub_ = create_publisher<sensor_msgs::msg::CameraInfo>("/oakd/rgb/camera_info", 10);
    RCLCPP_INFO(get_logger(), "OAK-D Lite pipeline wrapper initialized (DepthAI hardware or SITL bridge).");
  }
private:
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr rgb_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depth_pub_;
  rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr info_pub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<OakdPipelineNode>());
  rclcpp::shutdown();
  return 0;
}
