#include "Volatility.hpp"
#include <cmath>

std::vector<double> calculateEWMAVolatility(
    const std::vector<double>& logReturns,
    double lambda
)
{
    std::vector<double> volatility;

    if (logReturns.empty() || lambda <= 0.0 || lambda >= 1.0)
        return volatility;

    double variance = logReturns[0] * logReturns[0];

    volatility.push_back(std::sqrt(variance));

    for (std::size_t i = 1; i < logReturns.size(); ++i)
    {
        variance =
            lambda * variance +
            (1.0 - lambda) * logReturns[i] * logReturns[i];

        volatility.push_back(std::sqrt(variance));
    }

    return volatility;
}