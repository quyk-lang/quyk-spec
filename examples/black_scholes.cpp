#include <vector>
#include <cmath>

double erfc_approx(double x) {
    const double t = 1.0 / (1.0 + 0.5 * std::abs(x));

    const double tau = t * std::exp(
        -x * x - 1.26551223 +
        t * (1.00002368 +
        t * (0.37409196 +
        t * (0.09678418 +
        t * (-0.18628806 +
        t * (0.27886807 +
        t * (-1.13520398 +
        t * (1.48851587 +
        t * (-0.82215223 +
        t * 0.17087277)))))))));

    return x >= 0.0 ? tau : 2.0 - tau;
}

double normal_cdf(double x) {
    return 0.5 * erfc_approx(-x / std::sqrt(2.0));
}

void black_scholes(
    const std::vector<double>& stock,
    const std::vector<double>& strike,
    const std::vector<double>& maturity,
    double risk_free_rate,
    double volatility,
    std::vector<double> &prices
) {
    for (size_t i = 0; i < stock.size(); ++i) {
        double S = stock[i];
        double K = strike[i];
        double T = maturity[i];

        double d1 = (std::log(S / K) +
            (risk_free_rate +
             0.5 * volatility * volatility) * T) / (volatility * std::sqrt(T));

        double d2 = d1 - volatility * std::sqrt(T);

        prices[i] =
            S * normal_cdf(d1) -
            K * std::exp(-risk_free_rate * T) *
            normal_cdf(d2);
    }
}