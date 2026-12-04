// Paper #15: ROS 2 Humble nav2_core::GlobalPlanner inflation-aware 1m corridor A* stub
#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "nav2_core/global_planner.hpp"
#include "nav_msgs/msg/path.hpp"

namespace roxx_nav2 {
class CorridorAStarPlugin : public nav2_core::GlobalPlanner {
public:
  void configure(
      const rclcpp_lifecycle::LifecycleNode::WeakPtr &, std::string name,
      std::shared_ptr<tf2_ros::Buffer>,
      std::shared_ptr<nav2_costmap_2d::Costmap2DROS> costmap_ros) override {
    name_ = name;
    costmap_ = costmap_ros->getCostmap();
  }
  void cleanup() override {}
  void activate() override {}
  void deactivate() override {}
  nav_msgs::msg::Path createPlan(
      const geometry_msgs::msg::PoseStamped & start,
      const geometry_msgs::msg::PoseStamped & goal) override {
    nav_msgs::msg::Path path;
    path.header = start.header;
    path.poses.push_back(start);
    path.poses.push_back(goal);
    return path;
  }
private:
  std::string name_;
  nav2_costmap_2d::Costmap2D * costmap_{nullptr};
};
}  // namespace roxx_nav2

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(roxx_nav2::CorridorAStarPlugin, nav2_core::GlobalPlanner)
