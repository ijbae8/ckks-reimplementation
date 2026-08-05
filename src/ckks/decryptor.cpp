#include "decryptor.hpp"

Decryptor::Decryptor(CKKSParams &params, const PolyPair &secret_key)
    : params_(params), secret_key_(secret_key), ring_utils_(params) {}

Poly Decryptor::Decrypt(const Ciphertext &m) const {
    const int log_ql = params_.log_q0 + m.level * params_.log_p;
    const Poly uncentered = ring_utils_.Add(
        m.content.first,
        ring_utils_.Mult(m.content.second, secret_key_.second, log_ql),
        log_ql);
    return ring_utils_.Centering(uncentered, log_ql);
}
