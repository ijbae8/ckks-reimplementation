#include "sampler.hpp"
#include <algorithm>

Sampler::Sampler(CKKSParams &params, RNG& rng)
    : params_(params), rng_(rng) {
    const auto seed = static_cast<unsigned long>(rng());
    NTL::SetSeed(NTL::conv<NTL::ZZ>(seed));
    SetCumulative();
}

void Sampler::SetCumulative(const int cutoff) {
    const int bound = params_.sigma * cutoff;
    dg_cumulative_.resize(2*bound + 1);
    dg_lookup_.resize(2*bound + 1);

    double sum = 0;
    for (int i = -bound; i <= bound; i++) {
        const double prob = std::exp(-i*i/(2*params_.sigma*params_.sigma));

        sum += prob;
        dg_cumulative_[i+bound] = sum;
        dg_lookup_[i+bound] = i;
    }
    for (int i = 0; i < dg_cumulative_.size(); i++) {
        dg_cumulative_[i] /= sum;
    }
}

Poly Sampler::HWGSample() const {
    std::vector<int> choice(params_.N);
    for (int i = 0; i < choice.size(); i++) {
        choice[i] = i;
    }
    std::shuffle(choice.begin(), choice.end(), rng_);

    NTL::ZZX e;
    std::uniform_int_distribution<int> dist_sign(0, 1);
    for (std::size_t i = 0; i < params_.h; i++) {
        const int coeff = dist_sign(rng_) * 2 - 1;
        NTL::SetCoeff(e, choice[i], coeff);
    }
    return e;
}

Poly Sampler::UniformSample(const int log_q) const {
    Poly m;
    for (std::size_t i = 0; i < params_.N; i++) {
        NTL::ZZ coeff;
        NTL::RandomBnd(coeff, NTL::power2_ZZ(log_q));
        NTL::SetCoeff(m, i, coeff);
    }
    return m;
}

Poly Sampler::ZOSample() const {
    Poly m;
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (std::size_t i = 0; i < params_.N; i++) {
        const double r = dist(rng_);
        if (r < params_.rho/2) NTL::SetCoeff(m, i, 1);
        else if (r > 1 - params_.rho/2) NTL::SetCoeff(m, i, -1);
    }
    return m;
}

Poly Sampler::DGSample() const {
    Poly e;

    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int i = 0; i < params_.N; i++) {
        const double s = dist(rng_);
        const int index = std::lower_bound(dg_cumulative_.begin(), dg_cumulative_.end(), s) - dg_cumulative_.begin();
        NTL::SetCoeff(e, i, dg_lookup_[index]);
    }
    return e;
}