#pragma once
#include <algorithm>
#include <random>
#include <cmath>
#include <chrono>

#include "utils.hpp"
#include "../ckks/types.hpp"
#include "../ckks/decryptor.hpp"
#include "../ckks/encoder.hpp"
#include "../ckks/encryptor.hpp"
#include "../ckks/evaluator.hpp"
#include "../ckks/key_generator.hpp"


inline void Power2Test(CKKSParams& params, RNG& rng) {
    std::uniform_real_distribution<double> angle_dist(0.0, 1.0);
    ComplexVec z(params.N/2);
    for (auto & i : z) {
        const double angle = 2*pi*angle_dist(rng);
        i = {std::cos(angle), std::sin(angle)};
    }

    KeyGenerator key_generator(params, rng);
    const Keys keys = key_generator.Generate();
    const Encoder encoder(params);
    const Encryptor encryptor(params, keys.public_key, rng);
    const Decryptor decryptor(params, keys.secret_key);
    const Evaluator evaluator(params, keys.eval_key);

    const Poly m = encoder.Encode(z);
    Ciphertext ct = encryptor.Encrypt(m);
    int level = 0;
    std::chrono::duration<double, std::milli> total_duration(0);
    while (true) {
        ComplexVec result = encoder.Decode(decryptor.Decrypt(ct));
        ComplexVec diff(result.size());
        for (int i = 0; i < diff.size(); i++) {
            diff[i] = result[i] - z[i];
        }
        const double precision_bits = -std::log2(InfNorm(diff));
        std::cout << "Power 2 Test Level " << level << " Precision Bits: " << precision_bits << '\n';

        if (ct.level <= 0) {
            break;
        }
        level += 1;
        auto start = std::chrono::high_resolution_clock::now();
        ct = evaluator.Rescale(evaluator.Mult(ct, ct));
        auto end = std::chrono::high_resolution_clock::now();
        total_duration += end - start;

        for (int i = 0; i < z.size(); i++) {
            z[i] = z[i] * z[i];
        }
    }
    std::cout << "Power 2 Test Elapsed Time: " << total_duration.count() << "ms, Amortized Time: " << (total_duration.count()*2/params.N) << "ms\n";
}
