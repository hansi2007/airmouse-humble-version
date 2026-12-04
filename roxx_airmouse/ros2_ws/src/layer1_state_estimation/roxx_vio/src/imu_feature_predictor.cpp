#include "roxx_vio/imu_feature_predictor.hpp"
namespace roxx_vio {
void ImuFeaturePredictor::integrateGyro(double gx, double gy, double gz, double dt) {
  rx_ += gx * dt;
  ry_ += gy * dt;
  rz_ += gz * dt;
}
std::array<double, 2> ImuFeaturePredictor::predictPixelShift(double u, double v, double fx, double fy) const {
  return {u - ry_ * fx, v + rx_ * fy};
}
void ImuFeaturePredictor::reset() { rx_ = ry_ = rz_ = 0.0; }
}
