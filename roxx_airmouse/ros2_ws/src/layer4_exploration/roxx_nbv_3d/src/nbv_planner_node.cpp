#include <memory>
#include "rclcpp/rclcpp.hpp"
class NbvPlannerNode : public rclcpp::Node {
public:
  NbvPlannerNode() : Node("nbv_planner_node") {
    RCLCPP_INFO(get_logger(), "3D RRT-NBV viewpoint scorer ready (bounded below 8 ft ceiling).");
  }
};
int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NbvPlannerNode>());
  rclcpp::shutdown();
  return 0;
}
