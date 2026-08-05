#pragma once
#include "ring_utils.hpp"
#include "types.hpp"
#include "sampler.hpp"

class Encryptor {
public:
    Encryptor(CKKSParams& params, const PolyPair &public_key, RNG& rng);
    Ciphertext Encrypt(const Poly &m) const;

private:
    CKKSParams& params_;
    Sampler sampler_;
    PolyPair public_key_;
    RingUtils ring_utils_;
};
