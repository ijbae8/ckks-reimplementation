#include "evaluator.hpp"

#include "NTL/RR.h"

namespace NTL {
    class RR;
}

Evaluator::Evaluator(CKKSParams &params, const PolyPair &eval_key)
    : params_(params), eval_key_(eval_key), ring_utils_(params) {}

Ciphertext Evaluator::Add(const Ciphertext &a, const Ciphertext &b) const {
    const int level = std::min(a.level, b.level);
    const int log_ql = params_.log_q0 + level * params_.log_p;

    const Poly first = ring_utils_.Add(a.content.first, b.content.first, log_ql);
    const Poly second = ring_utils_.Add(a.content.second, b.content.second, log_ql);

    return {{first, second}, level};
}

Ciphertext Evaluator::Mult(const Ciphertext &a, const Ciphertext &b) const {
    const int level = std::min(a.level, b.level);
    const int log_ql = params_.log_q0 + level * params_.log_p;
    const int log_qlP = log_ql + params_.log_P;

    const Poly d0 = ring_utils_.Mult(a.content.first, b.content.first, log_ql);
    const Poly d1 = ring_utils_.Add(
        ring_utils_.Mult(a.content.first, b.content.second, log_ql),
        ring_utils_.Mult(a.content.second, b.content.first, log_ql),
        log_ql);
    const Poly d2 = ring_utils_.Mult(a.content.second, b.content.second, log_ql);

    Poly relin_first = ring_utils_.Mult(d2, eval_key_.first, log_qlP);
    Poly relin_second = ring_utils_.Mult(d2, eval_key_.second, log_qlP);

    const NTL::ZZ half_P = params_.P / 2;
    for (int i = 0; i < params_.N; i++) {
        NTL::ZZ coeff1 = NTL::coeff(relin_first, i);
        NTL::ZZ coeff2 = NTL::coeff(relin_second, i);
        NTL::SetCoeff(relin_first, i, (coeff1+half_P)/params_.P);
        NTL::SetCoeff(relin_second, i, (coeff2+half_P)/params_.P);
    }

    Poly first = ring_utils_.Add(d0, relin_first, log_ql);
    Poly second = ring_utils_.Add(d1, relin_second, log_ql);
    return {{first, second}, level};
}

Poly Evaluator::EncodeConst(const double r) const {
    Poly m;
    const NTL::ZZ coeff = NTL::RoundToZZ(NTL::conv<NTL::RR>(params_.p) * NTL::conv<NTL::RR>(r));
    NTL::SetCoeff(m, 0, coeff);
    return m;
}

Ciphertext Evaluator::AddConst(const Ciphertext &a, const Poly &b) const {
    const int log_ql = params_.log_q0 + a.level * params_.log_p;
    Poly first = ring_utils_.Add(a.content.first, b, log_ql);
    return {{first, a.content.second}, a.level};
}

Ciphertext Evaluator::MultConst(const Ciphertext &a, const Poly &b) const {
    const int log_ql = params_.log_q0 + a.level * params_.log_p;
    Poly first = ring_utils_.Mult(a.content.first, b, log_ql);
    Poly second = ring_utils_.Mult(a.content.second, b, log_ql);
    return {{first, second}, a.level};
}

Ciphertext Evaluator::Rescale(const Ciphertext &a, const int level) const {
    const int level0 = a.level;
    if (level0 < level) {
        throw std::invalid_argument("increasing level");
    }
    if (level < 0) {
        throw std::invalid_argument("negative level");
    }
    const NTL::ZZ denom = NTL::power2_ZZ(params_.log_p * (level0 - level));
    const NTL::ZZ denom_half = denom / 2;
    Poly first, second;
    for (int i = 0; i < params_.N; i++) {
        NTL::ZZ coeff1 = NTL::coeff(a.content.first, i);
        NTL::ZZ coeff2 = NTL::coeff(a.content.second, i);
        NTL::SetCoeff(first, i, (coeff1 + denom_half) / denom);
        NTL::SetCoeff(second, i, (coeff2 + denom_half) / denom);
    }
    return {{first, second}, level};
}

Ciphertext Evaluator::Rescale(const Ciphertext &a) const {
    return Rescale(a, a.level-1);
}
