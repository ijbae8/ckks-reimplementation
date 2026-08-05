#include "encryptor.hpp"

Encryptor::Encryptor(CKKSParams& params, const PolyPair &public_key, RNG& rng)
    : params_(params), sampler_(params, rng), public_key_(public_key), ring_utils_(params) {}

Ciphertext Encryptor::Encrypt(const Poly &m) const {
    const int log_qL = params_.log_q0 + params_.L * params_.log_p;
    const Poly v = sampler_.ZOSample();
    const Poly e0 = sampler_.DGSample();
    const Poly e1 = sampler_.DGSample();

    const Poly first = ring_utils_.Add(
        ring_utils_.Mult(v, public_key_.first, log_qL), m+e0, log_qL);
    const Poly second = ring_utils_.Add(
        ring_utils_.Mult(v, public_key_.second, log_qL), e1, log_qL);

    return {{first, second}, params_.L};
}
