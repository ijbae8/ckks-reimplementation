#pragma once
#include "types.hpp"

class Encoder {
public:
    Encoder(CKKSParams &ckks_params);
    Poly Encode(ComplexVec z) const;
    ComplexVec Decode(Poly m) const;

private:
    CKKSParams& params_;
};
