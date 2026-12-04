#pragma once
#include <cstdint>
#include <vector>
namespace roxx_exp {
struct FrontierCell { double x; double y; double gain; };
std::vector<FrontierCell> extractFrontiers(
    const std::vector<int8_t> & grid, int w, int h, double res, double ox, double oy);
}
