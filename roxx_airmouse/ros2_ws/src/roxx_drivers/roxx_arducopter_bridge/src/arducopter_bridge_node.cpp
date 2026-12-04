#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include "mavros_msgs/msg/state.hpp"
#include "mavros_msgs/srv/command_bool.hpp"
#include "mavros_msgs/srv/set_mode.hpp"
#include "roxx_interfaces/srv/set_mission_mode.hpp"

class ArducopterBridgeNode : public rclcpp::Node {
public:
  ArducopterBridgeNode() : Node("arducopter_bridge_node") {
    state_sub_ = create_subscription<mavros_msgs::msg::State>(
      "/mavros/state", 10,
      [this](const mavros_msgs::msg::State::SharedPtr msg) { fcu_state_ = *msg; });

    cmd_vel_sub_ = create_subscription<geometry_msgs::msg::Twist>(
      "/cmd_vel", 10,
      [this](const geometry_msgs::msg::Twist::SharedPtr msg) {
        geometry_msgs::msg::TwistStamped out;
        out.header.stamp = now();
        out.header.frame_id = "base_link";
        out.twist = *msg;
        mavros_vel_pub_->publish(out);
      });

    mavros_vel_pub_ = create_publisher<geometry_msgs::msg::TwistStamped>("/mavros/setpoint_velocity/cmd_vel", 10);
    arm_client_ = create_client<mavros_msgs::srv::CommandBool>("/mavros/cmd/arming");
    mode_client_ = create_client<mavros_msgs::srv::SetMode>("/mavros/set_mode");

    mission_srv_ = create_service<roxx_interfaces::srv::SetMissionMode>(
      "/roxx/arducopter/set_mission_mode",
      std::bind(&ArducopterBridgeNode::handleMissionMode, this, std::placeholders::_1, std::placeholders::_2));

    RCLCPP_INFO(get_logger(), "ArduCopter MAVROS bridge ready (ArduPilot EKF3 GUIDED/RTL/LAND).");
  }

private:
  void handleMissionMode(
      const std::shared_ptr<roxx_interfaces::srv::SetMissionMode::Request> req,
      std::shared_ptr<roxx_interfaces::srv::SetMissionMode::Response> res) {
    std::string target = "GUIDED";
    if (req->requested_mode == roxx_interfaces::srv::SetMissionMode::Request::MODE_ABORT) {
      target = "LAND";
    } else if (req->requested_mode == roxx_interfaces::srv::SetMissionMode::Request::MODE_RECALL_RTH) {
      target = "RTL";
    }
    if (mode_client_->service_is_ready()) {
      auto mreq = std::make_shared<mavros_msgs::srv::SetMode::Request>();
      mreq->custom_mode = target;
      mode_client_->async_send_request(mreq);
    }
    res->accepted = true;
    res->current_state = target;
    res->message = "Mode command dispatched to ArduCopter: " + target;
  }

  mavros_msgs::msg::State fcu_state_;
  rclcpp::Subscription<mavros_msgs::msg::State>::SharedPtr state_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr mavros_vel_pub_;
  rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr arm_client_;
  rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr mode_client_;
  rclcpp::Service<roxx_interfaces::srv::SetMissionMode>::SharedPtr mission_srv_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ArducopterBridgeNode>());
  rclcpp::shutdown();
  return 0;
}
