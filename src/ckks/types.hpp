#pragma once

#include <NTL/ZZX.h>
#include <complex>
#include <utility>
#include <vector>
#include <random>

using Complex = std::complex<double>;
using ComplexVec = std::vector<Complex>;
using Poly = NTL::ZZX;
using PolyPair = std::pair<Poly, Poly>;

using RNG = std::mt19937_64;

struct CKKSParams {
    int log_N;
    int log_p;
    int log_q0;
    int log_P;
    int L;

    int h;
    double sigma;
    double rho;

    int N;
    NTL::ZZ p;
    NTL::ZZ q0;
    NTL::ZZ P;

    CKKSParams(int log_N, int log_p, int log_q0, int log_P, int L, int h, double sigma, double rho);
};

struct Keys {
    PolyPair public_key;
    PolyPair secret_key;
    PolyPair eval_key;
};

struct Ciphertext {
    PolyPair content;
    int level;
};