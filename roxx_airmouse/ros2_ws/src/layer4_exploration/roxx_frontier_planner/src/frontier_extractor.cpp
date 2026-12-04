#include "roxx_frontier_planner/frontier_extractor.hpp"
namespace roxx_exp {
std::vector<FrontierCell> extractFrontiers(
    const std::vector<int8_t> & grid, int w, int h, double res, double ox, double oy) {
  std::vector<FrontierCell> out;
  for (int y = 1; y < h - 1; ++y) {
    for (int x = 1; x < w - 1; ++x) {
      int idx = y * w + x;
      if (grid[idx] != 0) continue;
      bool touches_unknown = (grid[idx-1] == -1 || grid[idx+1] == -1 || grid[idx-w] == -1 || grid[idx+w] == -1);
      if (touches_unknown) {
        out.push_back({ox + (x + 0.5) * res, oy + (y + 0.5) * res, 1.0});
      }
    }
  }
  return out;
}
}
