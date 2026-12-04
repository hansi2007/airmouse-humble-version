#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "roxx_interfaces/msg/frontier_target.hpp"
#include "roxx_frontier_planner/frontier_extractor.hpp"
#include "roxx_frontier_planner/fuel_tsp_tour.hpp"

class ExplorationNode : public rclcpp::Node {
public:
  ExplorationNode() : Node("exploration_node") {
    pub_ = create_publisher<roxx_interfaces::msg::FrontierTarget>("/roxx/frontier/target", 10);
    map_sub_ = create_subscription<nav_msgs::msg::OccupancyGrid>(
      "/map", 5, [this](const nav_msgs::msg::OccupancyGrid::SharedPtr m) {
        auto fs = roxx_exp::extractFrontiers(
          m->data, m->info.width, m->info.height, m->info.resolution,
          m->info.origin.position.x, m->info.origin.position.y);
        if (fs.empty()) return;
        auto tour = roxx_exp::orderFuelTour(fs, 0.0, 0.0);
        roxx_interfaces::msg::FrontierTarget tgt;
        tgt.header = m->header;
        tgt.target_pose.header = m->header;
        tgt.target_pose.pose.position.x = tour.front().x;
        tgt.target_pose.pose.position.y = tour.front().y;
        tgt.target_pose.pose.position.z = 1.25;
        tgt.cluster_size = static_cast<uint32_t>(fs.size());
        pub_->publish(tgt);
      });
    RCLCPP_INFO(get_logger(), "Frontier / FUEL exploration planner ready.");
  }
private:
  rclcpp::Publisher<roxx_interfaces::msg::FrontierTarget>::SharedPtr pub_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ExplorationNode>());
  rclcpp::shutdown();
  return 0;
}
