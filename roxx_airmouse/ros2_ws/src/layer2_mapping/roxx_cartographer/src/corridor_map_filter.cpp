#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"

class CorridorMapFilter : public rclcpp::Node {
public:
  CorridorMapFilter() : Node("corridor_map_filter") {
    pub_ = create_publisher<nav_msgs::msg::OccupancyGrid>("/map_filtered", 5);
    sub_ = create_subscription<nav_msgs::msg::OccupancyGrid>(
      "/map", 5, [this](const nav_msgs::msg::OccupancyGrid::SharedPtr m) { pub_->publish(*m); });
  }
private:
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr pub_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CorridorMapFilter>());
  rclcpp::shutdown();
  return 0;
}
