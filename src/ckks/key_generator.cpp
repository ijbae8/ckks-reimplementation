#include "key_generator.hpp"

#include <algorithm>
#include <NTL/ZZ.h>
#include <cmath>

KeyGenerator::KeyGenerator(CKKSParams &params, RNG& rng)
    : params_(params), sampler_(params, rng), ring_utils_(params) {
    const auto seed = static_cast<unsigned long>(rng());
    NTL::SetSeed(NTL::conv<NTL::ZZ>(seed));
}

Keys KeyGenerator::Generate() {
    const int log_qL = params_.log_q0 + params_.log_p * params_.L;
    const int log_qLP = log_qL + params_.log_P;
    Poly s = sampler_.HWGSample();
    Poly a = sampler_.UniformSample(log_qL);
    Poly e = sampler_.DGSample();

    Poly poly_1;
    NTL::SetCoeff(poly_1, 0, 1);

    const PolyPair secret_key = std::make_pair(poly_1, s);
    const PolyPair public_key = std::make_pair(
        ring_utils_.Add(e, -ring_utils_.Mult(a, s, log_qL), log_qL),
        a);

    const Poly a1 = sampler_.UniformSample(log_qLP);
    const Poly e1 = sampler_.DGSample();
    const NTL::ZZ P = NTL::power2_ZZ(params_.log_P);
    const Poly Ps2 = P * ring_utils_.Mult(s, s, log_qLP);
    const Poly e_as1 = ring_utils_.Add(e1, -ring_utils_.Mult(a1, s, log_qLP), log_qLP);
    const Poly b1 = ring_utils_.Add(e_as1, Ps2, log_qLP);
    const PolyPair eval_key = std::make_pair(b1, a1);

    return {public_key, secret_key, eval_key};
}
