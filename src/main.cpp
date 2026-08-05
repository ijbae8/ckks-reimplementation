#include "ckks/types.hpp"
#include "ckks/decryptor.hpp"
#include "ckks/encoder.hpp"
#include "ckks/encryptor.hpp"
#include "ckks/evaluator.hpp"
#include "ckks/key_generator.hpp"
#include <iostream>
#include <random>

int main() {
    CKKSParams params(4, 30, 30, 150, 3, 4, 3.2, 0.5);
    std::mt19937_64 rng(0);

    Encoder encoder(params);
    KeyGenerator keygen(params, rng);
    const auto [public_key, secret_key, eval_key] = keygen.Generate();

    Encryptor encryptor(params, public_key, rng);
    Decryptor decryptor(params, secret_key);
    Evaluator evaluator(params, eval_key);

    ComplexVec z1 = {{3, 4}, {2, 1}};
    ComplexVec z2 = {{5, -2}, {3, 3}};
    Poly m1 = encoder.Encode(z1);
    Poly m2 = encoder.Encode(z2);
    Ciphertext ct1 = encryptor.Encrypt(m1);
    Ciphertext ct2 = encryptor.Encrypt(m2);

    Ciphertext add = evaluator.Add(ct1, ct2);
    Ciphertext mult = evaluator.Rescale(evaluator.Mult(ct1, ct2));

    ComplexVec result1 = encoder.Decode(decryptor.Decrypt(add));
    ComplexVec result2 = encoder.Decode(decryptor.Decrypt(mult));
    for (auto e : result1) std::cout << e << ' ';
    std::cout << '\n';
    for (auto e : result2) std::cout << e << ' ';
    std::cout << '\n';
    return 0;
}
