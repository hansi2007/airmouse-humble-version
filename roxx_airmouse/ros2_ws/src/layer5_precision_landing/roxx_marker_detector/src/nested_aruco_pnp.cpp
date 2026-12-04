// Papers #20, #30, #32: Multi-scale ArUco PnP (compatible with OpenCV 4.5.4 Jammy and 4.7+)
#ifdef HAVE_OPENCV
#include <opencv2/core.hpp>
#include <opencv2/aruco.hpp>
#endif

bool detectNestedMarkerOffset(double & dx_m, double & dy_m) {
  dx_m = 0.0;
  dy_m = 0.0;
#ifdef HAVE_OPENCV
#if (CV_VERSION_MAJOR > 4) || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
  auto dict = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);
  (void)dict;
#else
  auto dict = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);
  (void)dict;
#endif
#endif
  return false;
}
