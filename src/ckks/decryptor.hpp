#pragma once
#include "ring_utils.hpp"
#include "sampler.hpp"
#include "types.hpp"

class Decryptor {
public:
    Decryptor(CKKSParams& params, const PolyPair &secret_key);
    Poly Decrypt(const Ciphertext &m) const;

private:
    CKKSParams& params_;
    PolyPair secret_key_;
    RingUtils ring_utils_;
};
