#pragma once
#include "types.hpp"

class DFTUtil {
public:
    DFTUtil() = delete;
    static ComplexVec DFT(const ComplexVec& values, int log_n, bool inverse=false);
    static void PrecomputeTwiddles(int log_n);
    static Complex RootPower(int n, int k);

private:
    static constexpr double kPi=3.14159265358979323846;
    static std::vector<ComplexVec> twiddles_;
    static void BitReversePermutation(ComplexVec& values);
    static void RecursiveDFT(ComplexVec& values, size_t start, int log_n, bool inverse);
};