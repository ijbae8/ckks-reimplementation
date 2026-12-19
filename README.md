This repository is a C++ reimplementation of the CKKS scheme(https://eprint.iacr.org/2016/421). Like the original paper, the implementation uses NTL C++ Library running over GMP. Selected results from the original paper have been reproduced. Large language models were not used in this codebase.

Implemented
 - Encoding, Decoding: canonical embedding on $N/2$ complex numbers, radix-2 FFT, iFFT
 - KeyGen and Encryption: public, secret, relin keys, sampled from distributions from the paper (ternary with fixed Hamming weight, discrete gaussian)
 - Homomorphic Evaluation: $ct+ct$, $ct\times ct$ with relinearization, $pt + ct$, $pt \times ct$, rescaling.

Tests run match performance results from the paper
 - $x^{16}$ by repeated squaring/rescaling: precision per level, total elapsed/amortized time
    - 13.61/12.61/11.61/10.61/9.62 bit precision per level
    - total 321ms, 0.0784ms/slot (paper: 0.07ms)
 - $e^x$ by Paterson-Stockmeyer method: total elapsed/amotized time
    - 12.51 bit precision
    - total 485ms, 0.119ms/slot (paper: 0.16ms)

 - $N=8192$, scale $\log p = 30$, base modulus $\log q = 35$, auxillary modulus $\log P = 155$, intial ciphertext level $L = 4$
 - single thread on 2.2GHz processor.