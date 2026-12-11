#pragma once
#include <complex>
#include <vector>

namespace sdr::dsp {
using Complex = std::complex<float>;

float estimate_cfo(const std::vector<Complex> &symbols, size_t half_len);

std::vector<Complex> freq_sync(const std::vector<Complex> &symbols,
                               size_t half_len);

} // namespace sdr::dsp
