#pragma once
#include"types.hpp"
#include <NTL/ZZ_p.h>
#include <NTL/ZZ_pX.h>

class RingUtils {
public:
    RingUtils(CKKSParams& params);

    Poly Reduce(const Poly& a, int log_modulus) const;

    Poly Add(const Poly& a, const Poly& b, int log_modulus) const;
    Poly Mult(const Poly& a, const Poly& b, int log_modulus) const;
    Poly Centering(const Poly& a, int log_modulus) const;

private:
    CKKSParams params_;
    static std::vector<NTL::ZZ_pContext> modulus_memory_;

    static void PrecomputeModulus(int log_modulus);
    static void SetModulus(int log_modulus);
};

