#pragma once
#include <array>
namespace roxx_vio {
class ImuFeaturePredictor {
public:
  void integrateGyro(double gx, double gy, double gz, double dt);
  std::array<double, 2> predictPixelShift(double u, double v, double fx, double fy) const;
  void reset();
private:
  double rx_{0.0}, ry_{0.0}, rz_{0.0};
};
}
