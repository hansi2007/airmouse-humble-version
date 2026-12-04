#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "roxx_interfaces/msg/survivor_detection.hpp"
#include "roxx_interfaces/msg/survivor_world_xy.hpp"

class HumanXyLocalizer : public rclcpp::Node {
public:
  HumanXyLocalizer() : Node("human_xy_localizer") {
    fx_ = declare_parameter("fx", 525.0);
    fy_ = declare_parameter("fy", 525.0);
    cx_ = declare_parameter("cx", 320.0);
    cy_ = declare_parameter("cy", 240.0);

    world_pub_ = create_publisher<roxx_interfaces::msg::SurvivorWorldXY>("/roxx/survivors/world_xy", 10);
    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/odometry/filtered", 20, [this](const nav_msgs::msg::Odometry::SharedPtr o) { latest_odom_ = *o; has_odom_ = true; });
    det_sub_ = create_subscription<roxx_interfaces::msg::SurvivorDetection>(
      "/roxx/survivors/detections", 10, [this](const roxx_interfaces::msg::SurvivorDetection::SharedPtr d) {
        if (!has_odom_ || d->depth_m <= 0.1f) return;
        const double u = 0.5 * (d->bbox_x_min + d->bbox_x_max);
        const double v = 0.5 * (d->bbox_y_min + d->bbox_y_max);
        const double z_cam = d->depth_m;
        const double x_cam = ((u - cx_) / fx_) * z_cam;
        const double y_cam = ((v - cy_) / fy_) * z_cam;
        // Camera optical RDF -> base_link FLU (+X forward, +Y left, +Z up) simplified mount
        roxx_interfaces::msg::SurvivorWorldXY out;
        out.header = d->header;
        out.header.frame_id = "world";
        out.survivor_id = d->track_id;
        out.world_x_m = latest_odom_.pose.pose.position.x + z_cam;
        out.world_y_m = latest_odom_.pose.pose.position.y - x_cam;
        out.world_z_m = latest_odom_.pose.pose.position.z - y_cam;
        out.confidence = d->confidence;
        out.relative_to_aruco_origin = true;
        world_pub_->publish(out);
      });
    RCLCPP_INFO(get_logger(), "Human (X,Y) localizer ready (K^-1*[u,v,1]^T*d -> GTSAM world).");
  }
private:
  double fx_{525.0}, fy_{525.0}, cx_{320.0}, cy_{240.0};
  bool has_odom_{false};
  nav_msgs::msg::Odometry latest_odom_;
  rclcpp::Publisher<roxx_interfaces::msg::SurvivorWorldXY>::SharedPtr world_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<roxx_interfaces::msg::SurvivorDetection>::SharedPtr det_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<HumanXyLocalizer>());
  rclcpp::shutdown();
  return 0;
}
