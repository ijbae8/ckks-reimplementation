#include "ring_utils.hpp"

std::vector<NTL::ZZ_pContext> RingUtils::modulus_memory_ = {};

RingUtils::RingUtils(CKKSParams &params)
    :params_(params) {
    PrecomputeModulus(params_.log_q0 + params_.L * params_.log_p + params_.log_P);
}

void RingUtils::PrecomputeModulus(const int log_modulus) {
    if (modulus_memory_.size() > log_modulus) return;
    const int log_modulus0 = modulus_memory_.size() - 1;
    modulus_memory_.resize(log_modulus+1);
    for (int i = log_modulus0+1; i <= log_modulus; i++) {
        if (i == 0) continue;
        NTL::ZZ modulus = NTL::power2_ZZ(i);
        NTL::ZZ_p::init(modulus);
        modulus_memory_[i].save();
    }
}

void RingUtils::SetModulus(const int log_modulus) {
    if (modulus_memory_.size() <= log_modulus) {
        PrecomputeModulus(log_modulus);
    }
    modulus_memory_[log_modulus].restore();
}

Poly RingUtils::Reduce(const Poly &a, const int log_modulus) const {
    SetModulus(log_modulus);
    NTL::ZZ_pX poly = NTL::conv<NTL::ZZ_pX>(a);
    for (int i = NTL::deg(poly); i >= params_.N; i--) {
        NTL::ZZ_p fold = NTL::coeff(poly, i-params_.N) - NTL::coeff(poly, i);
        NTL::SetCoeff(poly, i-params_.N, fold);
    }
    poly.rep.SetLength(params_.N);
    poly.normalize();
    return NTL::conv<NTL::ZZX>(poly);
}

Poly RingUtils::Add(const Poly& a, const Poly& b, const int log_modulus) const {
    SetModulus(log_modulus);
    const NTL::ZZ_pX a_p = NTL::conv<NTL::ZZ_pX>(a);
    const NTL::ZZ_pX b_p = NTL::conv<NTL::ZZ_pX>(b);

    return NTL::conv<NTL::ZZX>(a_p + b_p);
}

Poly RingUtils::Mult(const Poly &a, const Poly &b, const int log_modulus) const {
    SetModulus(log_modulus);
    const NTL::ZZ_pX a_p = NTL::conv<NTL::ZZ_pX>(a);
    const NTL::ZZ_pX b_p = NTL::conv<NTL::ZZ_pX>(b);
    NTL::ZZ_pX c;
    NTL::mul(c, a_p, b_p);
    return Reduce(NTL::conv<NTL::ZZX>(c), log_modulus);
}

Poly RingUtils::Centering(const Poly &a, const int log_modulus) const {
    Poly centered;
    const NTL::ZZ modulus = NTL::power2_ZZ(log_modulus);
    const NTL::ZZ half_modulus = NTL::power2_ZZ(log_modulus - 1);
    for (int i = 0; i < params_.N; i++) {
        NTL::ZZ coeff = NTL::coeff(a, i);
        if (coeff > half_modulus) coeff -= modulus;
        NTL::SetCoeff(centered, i, coeff);
    }
    return centered;
}
