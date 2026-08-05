#include "encoder.hpp"
#include "dft_util.hpp"
#include <NTL/RR.h>

Encoder::Encoder(CKKSParams &ckks_params)
    : params_(ckks_params)
{
    DFTUtil::PrecomputeTwiddles(ckks_params.log_N);
}

Poly Encoder::Encode(ComplexVec z) const {
    z.resize(params_.N/2);
    ComplexVec unwinded_z(params_.N);

    int pos = 1;
    for (int i = 0; i < params_.N/2; i++) {
        std::size_t idx = (pos-1)/2;
        unwinded_z[idx] = z[i];
        unwinded_z[params_.N - 1 - idx] = std::conj(z[i]);
        pos = (5 * pos) % (2 * params_.N);
    }

    ComplexVec shifted_coeffs = DFTUtil::DFT(unwinded_z, params_.log_N);
    Poly m;

    for (std::size_t i = 0; i < params_.N; i++) {
        Complex temp = shifted_coeffs[i] * DFTUtil::RootPower(2*params_.N, -i) / static_cast<double>(params_.N);
        NTL::RR coeff = NTL::conv<NTL::RR>(std::ldexp(temp.real(), params_.log_p));
        NTL::SetCoeff(m, i, NTL::RoundToZZ(coeff));
    }

    return m;
}

ComplexVec Encoder::Decode(Poly m) const {
    ComplexVec shifted(params_.N);
    for (std::size_t i = 0; i < params_.N; i++) {
        NTL::ZZ scaled_coeff = NTL::coeff(m, i);
        NTL::RR unscaled_coeff = NTL::conv<NTL::RR>(scaled_coeff) * NTL::power2_RR(-params_.log_p);
        shifted[i] = NTL::conv<double>(unscaled_coeff) * DFTUtil::RootPower(2*params_.N, i);
    }

    ComplexVec unwind_z = DFTUtil::DFT(shifted, params_.log_N, true);
    ComplexVec z(params_.N/2);
    int pos = 1;
    for (std::size_t i = 0; i < params_.N/2; i++) {
        z[i] = unwind_z[(pos-1)/2];
        pos = (pos * 5) % (2 * params_.N);
    }

    return z;
}
