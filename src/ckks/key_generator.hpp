#pragma once
#include "types.hpp"
#include <random>

#include "ring_utils.hpp"
#include "sampler.hpp"

class KeyGenerator {
public:
    KeyGenerator(CKKSParams &params, RNG& rng);
    Keys Generate();

private:
    CKKSParams& params_;
    Sampler sampler_;
    RingUtils ring_utils_;
};
