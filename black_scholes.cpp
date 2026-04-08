#include "black_scholes.hpp"

#include <cmath>
#include <limits>

namespace bs {

double norm_cdf(double x) {
  return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double european_call(double S, double K, double T, double sigma, double r) {
  if (S <= 0.0 || K <= 0.0) {
    return std::numeric_limits<double>::quiet_NaN();
  }
  if (T <= 0.0) {
    return std::max(S - K, 0.0);
  }
  if (sigma <= 0.0) {
    return std::max(S - K * std::exp(-r * T), 0.0);
  }

  const double sqrtT = std::sqrt(T);
  const double d1 =
      (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrtT);
  const double d2 = d1 - sigma * sqrtT;
  return S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);
}

double european_put(double S, double K, double T, double sigma, double r) {
  if (S <= 0.0 || K <= 0.0) {
    return std::numeric_limits<double>::quiet_NaN();
  }
  if (T <= 0.0) {
    return std::max(K - S, 0.0);
  }
  if (sigma <= 0.0) {
    return std::max(K * std::exp(-r * T) - S, 0.0);
  }

  const double sqrtT = std::sqrt(T);
  const double d1 =
      (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrtT);
  const double d2 = d1 - sigma * sqrtT;
  return K * std::exp(-r * T) * norm_cdf(-d2) - S * norm_cdf(-d1);
}

}  // namespace bs
