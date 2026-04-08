#include "black_scholes.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>

namespace {

bool read_positive(const char* label, double& out) {
  std::cout << label;
  if (!(std::cin >> out) || out <= 0.0) {
    return false;
  }
  return true;
}

bool read_nonnegative(const char* label, double& out) {
  std::cout << label;
  if (!(std::cin >> out) || out < 0.0) {
    return false;
  }
  return true;
}

}  // namespace

int main() {
  std::cout << std::fixed << std::setprecision(6);
  std::cout << "Black-Scholes-Merton European option pricer\n";
  std::cout << "Inputs: spot S, strike K, time to expiry T (years), volatility sigma (annual), "
               "risk-free rate r (continuous, annual).\n";

  double S = 0.0, K = 0.0, T = 0.0, sigma = 0.0, r = 0.0;

  if (!read_positive("Current stock price S: ", S) ||
      !read_positive("Strike price K: ", K) ||
      !read_nonnegative("Time to expiration T (years): ", T) ||
      !read_nonnegative("Volatility sigma (annual, e.g. 0.20 for 20%): ", sigma) ||
      !(std::cout << "Risk-free rate r (continuous, annual, e.g. 0.05 for 5%): ",
        std::cin >> r)) {
    std::cerr << "Invalid input.\n";
    return 1;
  }

  const double call = bs::european_call(S, K, T, sigma, r);
  const double put = bs::european_put(S, K, T, sigma, r);
  if (std::isnan(call) || std::isnan(put)) {
    std::cerr << "S and K must be positive.\n";
    return 1;
  }

  std::cout << "\nTheoretical European call price: " << call << '\n';
  std::cout << "Theoretical European put price:  " << put << '\n';
  return 0;
}
