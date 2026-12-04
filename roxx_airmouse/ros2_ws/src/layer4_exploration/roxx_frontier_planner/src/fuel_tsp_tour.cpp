// Paper #13: Nearest-neighbor incremental tour approximation for frontier clusters
#include <cmath>
#include "roxx_frontier_planner/fuel_tsp_tour.hpp"

namespace roxx_exp {
std::vector<FrontierCell> orderFuelTour(const std::vector<FrontierCell> & frontiers, double cur_x, double cur_y) {
  std::vector<FrontierCell> rem = frontiers;
  std::vector<FrontierCell> ordered;
  double x = cur_x, y = cur_y;
  while (!rem.empty()) {
    size_t best_i = 0;
    double best_d = 1e9;
    for (size_t i = 0; i < rem.size(); ++i) {
      double d = std::hypot(rem[i].x - x, rem[i].y - y);
      if (d < best_d) { best_d = d; best_i = i; }
    }
    ordered.push_back(rem[best_i]);
    x = rem[best_i].x; y = rem[best_i].y;
    rem.erase(rem.begin() + static_cast<long>(best_i));
  }
  return ordered;
}
}
