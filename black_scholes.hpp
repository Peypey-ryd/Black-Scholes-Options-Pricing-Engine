#pragma once

namespace bs {

// Standard normal cumulative distribution Phi(x).
double norm_cdf(double x);

// Black-Scholes-Merton European options (no dividend yield).
// S, K > 0; T in years; sigma annualized; r continuously compounded.
// Returns NaN if S<=0 or K<=0.
double european_call(double S, double K, double T, double sigma, double r);
double european_put(double S, double K, double T, double sigma, double r);

}  // namespace bs
