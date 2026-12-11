#include "dsp/freq_sync.hpp"
#include <cmath>
#include <vector>

namespace sdr::dsp {
using Complex = std::complex<float>;

namespace {
constexpr float TWO_PI = 6.28318530717958647692f;
}

float estimate_cfo(const std::vector<Complex> &symbols, size_t half_len) {
  if (half_len == 0 || symbols.size() < 2 * half_len) {
    return 0.0f;
  }

  float max_M = 0.0f;
  Complex best_P(0.0f, 0.0f);

  for (size_t d = 0; d <= symbols.size() - 2 * half_len; ++d) {
    Complex P(0.0f, 0.0f);
    float R = 0.0f;
    for (size_t k = 0; k < half_len; ++k) {
      P += std::conj(symbols[d + k]) * symbols[d + half_len + k];
      R += std::norm(symbols[d + half_len + k]);
    }

    float M = (R > 1e-9f) ? (std::norm(P) / (R * R)) : 0.0f;
    if (M > max_M) {
      max_M = M;
      best_P = P;
    }
  }

  if (max_M < 0.6f) {
    return 0.0f;
  }

  float phi = std::arg(best_P);
  return phi / (TWO_PI * static_cast<float>(half_len));
}

std::vector<Complex> freq_sync(const std::vector<Complex> &symbols,
                               size_t half_len) {
  float eps = estimate_cfo(symbols, half_len);
  if (std::abs(eps) < 1e-7f) {
    return symbols;
  }

  std::vector<Complex> out;
  out.reserve(symbols.size());

  for (size_t n = 0; n < symbols.size(); ++n) {
    out.push_back(symbols[n] *
                  std::polar(1.0f, -TWO_PI * eps * static_cast<float>(n)));
  }

  return out;
}

} // namespace sdr::dsp
