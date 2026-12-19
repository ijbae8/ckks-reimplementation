#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>
#include <random>

#include "utils.hpp"
#include "../ckks/decryptor.hpp"
#include "../ckks/encoder.hpp"
#include "../ckks/encryptor.hpp"
#include "../ckks/evaluator.hpp"
#include "../ckks/key_generator.hpp"
#include "../ckks/types.hpp"

inline void ExpTest(CKKSParams& params, RNG& rng) {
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
    std::chrono::duration<double, std::milli> total_duration(0);

    auto start = std::chrono::high_resolution_clock::now();
    auto ct2 = evaluator.Rescale(evaluator.Mult(ct, ct));
    auto ct3 = evaluator.Rescale(evaluator.Mult(ct2, ct));
    auto ct4 = evaluator.Rescale(evaluator.Mult(ct2, ct2));
    auto ct8 = evaluator.Rescale(evaluator.Mult(ct4, ct4));

    auto a = evaluator.AddConst(ct, evaluator.EncodeConst(1.0));
    a = evaluator.Add(a, evaluator.Rescale(evaluator.MultConst(ct2, evaluator.EncodeConst(1.0/2))));
    a = evaluator.Add(a, evaluator.Rescale(evaluator.MultConst(ct3, evaluator.EncodeConst(1.0/6))));

    auto b = evaluator.Rescale(evaluator.MultConst(ct, evaluator.EncodeConst(1.0/120)));
    b = evaluator.AddConst(b, evaluator.EncodeConst(1.0/24));
    b = evaluator.Add(b, evaluator.Rescale(evaluator.MultConst(ct2, evaluator.EncodeConst(1.0/720))));
    b = evaluator.Add(b, evaluator.Rescale(evaluator.MultConst(ct3, evaluator.EncodeConst(1.0/5040))));
    b = evaluator.Rescale(evaluator.Mult(b, ct4));

    auto c = evaluator.Rescale(evaluator.MultConst(ct8, evaluator.EncodeConst(1.0/40320)));

    auto result = evaluator.Add(evaluator.Add(a, b), c);

    auto end = std::chrono::high_resolution_clock::now();
    total_duration = end - start;
    auto m1 = decryptor.Decrypt(result);
    auto z1 = encoder.Decode(m1);

    ComplexVec diff(params.N/2);
    for(int i = 0; i < z.size(); i++) {
        const Complex expected = std::exp(z[i]);
        diff[i] = z1[i] - expected;
    }
    const double precision_bits = -std::log2(InfNorm(diff));

    std::cout << "Exp Test Precision Bits: " << precision_bits << '\n';
    std::cout << "Exp Test Elapsed Time: " << total_duration.count() << "ms, Amortized Time: " << (total_duration.count()*2/params.N) << "ms\n";
}
