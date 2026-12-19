#pragma once
#include "ring_utils.hpp"
#include "types.hpp"

class Evaluator {
public:
    Evaluator(CKKSParams& params, const PolyPair &eval_key);
    Ciphertext Add(const Ciphertext& a, const Ciphertext& b) const;
    Ciphertext Mult(const Ciphertext &a, const Ciphertext &b) const;

    Poly EncodeConst(double r) const;
    Ciphertext AddConst(const Ciphertext &a, const Poly &b) const;
    Ciphertext MultConst(const Ciphertext &a, const Poly &b) const;

    Ciphertext Rescale(const Ciphertext& a, int level) const;
    Ciphertext Rescale(const Ciphertext& a) const;

private:
    CKKSParams& params_;
    PolyPair eval_key_;
    RingUtils ring_utils_;
};
