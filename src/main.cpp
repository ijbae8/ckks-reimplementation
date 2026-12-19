#include "ckks/types.hpp"
#include "ckks/decryptor.hpp"
#include "ckks/encoder.hpp"
#include "ckks/encryptor.hpp"
#include "ckks/evaluator.hpp"
#include "ckks/key_generator.hpp"
#include "tests/power_2_test.hpp"
#include "tests/exp_test.hpp"
#include <iostream>
#include <random>

int main() {
    CKKSParams params(13, 30, 35, 155, 4, 64, 3.2, 0.5);
    std::mt19937_64 rng(0);

    Power2Test(params, rng);
    ExpTest(params, rng);
    return 0;
}
