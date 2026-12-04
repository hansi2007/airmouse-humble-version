#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "roxx_interfaces/msg/survivor_world_xy.hpp"
#include "roxx_interfaces/msg/health_telemetry.hpp"

class GcsBridgeNode : public rclcpp::Node {
public:
  GcsBridgeNode() : Node("gcs_bridge_node") {
    map_sub_ = create_subscription<nav_msgs::msg::OccupancyGrid>(
      "/map", 5, [this](const nav_msgs::msg::OccupancyGrid::SharedPtr m) {
        last_map_cells_ = m->data.size();
      });
    surv_sub_ = create_subscription<roxx_interfaces::msg::SurvivorWorldXY>(
      "/roxx/survivors/world_xy", 10, [this](const roxx_interfaces::msg::SurvivorWorldXY::SharedPtr s) {
        RCLCPP_INFO(get_logger(), "[GCS RF] Survivor #%u -> (X=%.2f, Y=%.2f) Box=%s",
                    s->survivor_id, s->world_x_m, s->world_y_m, s->grid_box_id.c_str());
      });
    health_sub_ = create_subscription<roxx_interfaces::msg::HealthTelemetry>(
      "/roxx/mission/health", 5, [this](const roxx_interfaces::msg::HealthTelemetry::SharedPtr h) {
        last_state_ = h->mission_state;
      });
    RCLCPP_INFO(get_logger(), "GCS local-RF bridge active (Start/Abort-only autonomy link).");
  }
private:
  size_t last_map_cells_{0};
  std::string last_state_{"DISARMED"};
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
  rclcpp::Subscription<roxx_interfaces::msg::SurvivorWorldXY>::SharedPtr surv_sub_;
  rclcpp::Subscription<roxx_interfaces::msg::HealthTelemetry>::SharedPtr health_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<GcsBridgeNode>());
  rclcpp::shutdown();
  return 0;
}
