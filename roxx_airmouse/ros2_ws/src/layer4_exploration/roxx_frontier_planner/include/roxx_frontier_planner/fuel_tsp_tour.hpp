#pragma once
#include <vector>
#include "roxx_frontier_planner/frontier_extractor.hpp"
namespace roxx_exp {
std::vector<FrontierCell> orderFuelTour(const std::vector<FrontierCell> & frontiers, double cur_x, double cur_y);
}
