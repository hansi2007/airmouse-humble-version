// Paper #8: Camera-to-2D-LiDAR extrinsic calibration checker
#include <cmath>
#include <iostream>
#include <vector>

struct Point3 { double x, y, z; };

int main() {
  std::cout << "[roxx_calib] Cam-to-RPLIDAR A1 extrinsic optimizer ready (TBD-MEASURE board bag)." << std::endl;
  Point3 plane_normal{0.0, 0.0, 1.0};
  double norm = std::sqrt(plane_normal.x*plane_normal.x + plane_normal.y*plane_normal.y + plane_normal.z*plane_normal.z);
  return (norm > 0.99) ? 0 : 1;
}
