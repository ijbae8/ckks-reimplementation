#include "types.hpp"

CKKSParams::CKKSParams(const int log_N, const int log_p, const int log_q0, const int log_P, const int L, const int h, const double sigma, const double rho)
    : log_N(log_N), log_p(log_p), log_q0(log_q0), log_P(log_P), L(L), h(h), sigma(sigma), rho(rho)
{
    N = 1 << log_N;
    p = NTL::power2_ZZ(log_p);
    q0 = NTL::power2_ZZ(log_q0);
    P = NTL::power2_ZZ(log_P);
}
