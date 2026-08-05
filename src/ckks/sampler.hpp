#pragma once
#include "types.hpp"

class Sampler {
public:
    Sampler(CKKSParams& params, RNG& rng);

    Poly HWGSample() const;
    Poly UniformSample(int log_q) const;
    Poly ZOSample() const;
    Poly DGSample() const;

private:
    CKKSParams& params_;
    RNG& rng_;
    std::vector<double> dg_cumulative_;
    std::vector<int> dg_lookup_;

    void SetCumulative(int cutoff=6);
};
