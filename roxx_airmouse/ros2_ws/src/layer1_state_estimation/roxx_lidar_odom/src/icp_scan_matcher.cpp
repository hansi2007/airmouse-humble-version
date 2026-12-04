#include <vector>
#include <utility>
std::pair<double, double> estimate2dShift(const std::vector<float> & prev, const std::vector<float> & curr) {
  if (prev.empty() || prev.size() != curr.size()) return {0.0, 0.0};
  return {0.0, 0.0};
}
