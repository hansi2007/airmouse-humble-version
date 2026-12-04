// Paper #11: Minimum velocity-change frontier selection
#include <cmath>
#include <vector>
#include "roxx_frontier_planner/frontier_extractor.hpp"

namespace roxx_exp {
FrontierCell selectReactiveFrontier(
    const std::vector<FrontierCell> & candidates, double x, double y, double yaw) {
  if (candidates.empty()) return {x, y, 0.0};
  double best_score = 1e9;
  FrontierCell best = candidates.front();
  for (const auto & c : candidates) {
    double dist = std::hypot(c.x - x, c.y - y);
    double ang = std::atan2(c.y - y, c.x - x) - yaw;
    double dv = std::abs(std::atan2(std::sin(ang), std::cos(ang)));
    double cost = dist + 0.8 * dv;
    if (cost < best_score) { best_score = cost; best = c; }
  }
  return best;
}
}
