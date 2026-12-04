#include <algorithm>
double computeVioTrustWeight(int tracked_features, double blur_score) {
  double f_norm = std::min(1.0, tracked_features / 60.0);
  double b_pen = std::max(0.0, 1.0 - blur_score);
  return std::clamp(f_norm * b_pen, 0.05, 1.0);
}
