#pragma once
#include "../ckks/types.hpp"

const double pi = acos(-1);

inline double InfNorm(const ComplexVec& z) {
    double max = -1;
    for (auto e: z) {
        max = std::max(std::abs(e), max);
    }
    return max;
}