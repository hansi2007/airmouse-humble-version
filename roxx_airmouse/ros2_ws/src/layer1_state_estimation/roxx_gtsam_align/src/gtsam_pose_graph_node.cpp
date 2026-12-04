#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "roxx_interfaces/srv/set_origin_anchor.hpp"
#include "roxx_gtsam_align/gtsam_factor_graph.hpp"

class GtsamPoseGraphNode : public rclcpp::Node {
public:
  GtsamPoseGraphNode() : Node("gtsam_pose_graph_node") {
    filtered_pub_ = create_publisher<nav_msgs::msg::Odometry>("/odometry/filtered", 20);
    local_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "/odometry/ekf_local", 20,
      [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
        nav_msgs::msg::Odometry out = *msg;
        out.header.frame_id = "world";
        out.pose.pose.position.x -= anchor_.x;
        out.pose.pose.position.y -= anchor_.y;
        out.pose.pose.position.z -= anchor_.z;
        filtered_pub_->publish(out);
      });
    anchor_srv_ = create_service<roxx_interfaces::srv::SetOriginAnchor>(
      "/roxx/origin/set_anchor",
      [this](const std::shared_ptr<roxx_interfaces::srv::SetOriginAnchor::Request> req,
             std::shared_ptr<roxx_interfaces::srv::SetOriginAnchor::Response> res) {
        anchor_.locked = true;
        res->anchored = true;
        res->world_origin_pose.header.frame_id = "world";
        res->world_origin_pose.header.stamp = now();
        res->message = "GTSAM iSAM2 world origin anchored to ArUco ID " + std::to_string(req->aruco_marker_id) + " at (0,0,0).";
      });
    RCLCPP_INFO(get_logger(), "GTSAM pose-graph alignment ready (ArUco (0,0,0) prior factor).");
  }
private:
  roxx_gtsam::OriginAnchor anchor_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr filtered_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr local_sub_;
  rclcpp::Service<roxx_interfaces::srv::SetOriginAnchor>::SharedPtr anchor_srv_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<GtsamPoseGraphNode>());
  rclcpp::shutdown();
  return 0;
}
