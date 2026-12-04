// Paper #12: RRT-based NBV branch scoring respecting 8 ft ceiling
#include <algorithm>
double clampCeilingZ(double z_m) { return std::clamp(z_m, 0.6, 2.0); }
