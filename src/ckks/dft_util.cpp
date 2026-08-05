#include "dft_util.hpp"

std::vector<ComplexVec> DFTUtil::twiddles_ = {};

ComplexVec DFTUtil::DFT(const ComplexVec &values, const int log_n, const bool inverse) {
    const std::size_t n = 1 << log_n;
    ComplexVec result(values);
    result.resize(n);
    BitReversePermutation(result);
    RecursiveDFT(result, 0, log_n, inverse);
    return result;
}

Complex DFTUtil::RootPower(const int n, const int k) {
    const double angle = 2 * kPi * k / n;
    return {std::cos(angle), std::sin(angle)};
}

void DFTUtil::BitReversePermutation(ComplexVec &values) {
    const std::size_t n = values.size();
    for (std::size_t i = 1, j = 0; i < n; ++i) {
        std::size_t bit = n >> 1;
        for (; (j & bit) != 0; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;

        if (i < j) {
            std::swap(values[i], values[j]);
        }
    }
}

void DFTUtil::RecursiveDFT(ComplexVec& values, const size_t start, const int log_n, const bool inverse) {
    const int n = 1 << log_n;
    if (n == 1) return;

    const std::size_t half = n/2;
    RecursiveDFT(values, start, log_n-1, inverse);
    RecursiveDFT(values, start+half, log_n-1, inverse);

    for (std::size_t k = 0; k < half; k++) {
        Complex even = values[start+k];
        Complex odd = values[start+half+k];
        if (inverse) odd *= twiddles_[log_n][(n-k) % n];
        else odd *= twiddles_[log_n][k];

        values[start+k] = even + odd;
        values[start+half+k] = even - odd;
    }
}

void DFTUtil::PrecomputeTwiddles(const int log_n) {
    if (twiddles_.size() > log_n) return;
    const std::size_t log_n0 = twiddles_.size();
    twiddles_.resize(log_n + 1);
    for (std::size_t i = log_n0; i <= log_n; i++) {
        const int n = 1 << i;
        twiddles_[i].resize(n+1);
        for (std::size_t k = 0; k <= n; k++) {
            twiddles_[i][k] = RootPower(n, -k);
        }
    }
}
