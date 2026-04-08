# Black-Scholes options pricing

A small C++ library and CLI that price **European** call and put options with the **Black-Scholes-Merton** model (no dividend yield, continuous compounding for the risk-free rate).

## Model

With spot \(S\), strike \(K\), time to expiry \(T\) (years), volatility \(\sigma\), and risk-free rate \(r\):

\[
d_1 = \frac{\ln(S/K) + (r + \sigma^2/2)\,T}{\sigma\sqrt{T}}, \quad
d_2 = d_1 - \sigma\sqrt{T}
\]

**Call**

\[
C = S\,\Phi(d_1) - K e^{-rT}\,\Phi(d_2)
\]

**Put**

\[
P = K e^{-rT}\,\Phi(-d_2) - S\,\Phi(-d_1)
\]

Here \(\Phi\) is the standard normal cumulative distribution function.

**Limits:** `T = 0` returns intrinsic value; `sigma = 0` returns the discounted intrinsic of the forward; invalid `S` or `K` (`<= 0`) yields NaN from the library functions.

## Layout

| Path | Role |
|------|------|
| `include/black_scholes.hpp` | public API: `norm_cdf`, `european_call`, `european_put` |
| `src/black_scholes.cpp` | implementations |
| `src/main.cpp` | interactive CLI |

## Build

**CMake** (recommended):

```bash
cd cpp
cmake -S . -B build
cmake --build build
```

The executable is `build/black_scholes_pricer` (on Windows, `build\Release\black_scholes_pricer.exe` or `build\Debug\...` depending on generator).

**Single command** (if you prefer not to use CMake):

```bash
g++ -std=c++17 -O2 -Wall -Wextra -I include -o black_scholes_pricer src/main.cpp src/black_scholes.cpp
```

## Run

```bash
./black_scholes_pricer
```

Enter prompts in order: `S`, `K`, `T`, `sigma`, `r`. Example: `S=100`, `K=100`, `T=1`, `sigma=0.2`, `r=0.05` gives a call price of about **10.45** and a matching put via put–call parity.

## License

Same as the parent repository.
