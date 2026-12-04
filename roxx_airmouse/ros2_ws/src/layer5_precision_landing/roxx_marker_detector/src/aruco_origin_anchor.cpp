#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "roxx_interfaces/srv/set_origin_anchor.hpp"

class ArucoOriginAnchor : public rclcpp::Node {
public:
  ArucoOriginAnchor() : Node("aruco_origin_anchor") {
    declare_parameter("outer_marker_id", 0);
    declare_parameter("inner_marker_id", 1);
    anchor_client_ = create_client<roxx_interfaces::srv::SetOriginAnchor>("/roxx/origin/set_anchor");
    RCLCPP_INFO(get_logger(), "ArUco (0,0,0) world origin anchor monitor ready.");
  }
private:
  rclcpp::Client<roxx_interfaces::srv::SetOriginAnchor>::SharedPtr anchor_client_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ArucoOriginAnchor>());
  rclcpp::shutdown();
  return 0;
}
