
#include "MonteCarlo.hpp"

#include <random>
#include <cmath>
#include <vector>

std::vector<std::vector<double>> simulateMonteCarlo(
    double initialPrice,
    double annualLogDrift,
    double annualVolatility,
    int tradingDays,
    int numberOfPaths,
    unsigned int seed
)
{
    std::vector<std::vector<double>> paths;

    if (initialPrice <= 0.0 ||
        annualVolatility < 0.0 ||
        tradingDays <= 0 ||
        numberOfPaths <= 0)
    {
        return paths;
    }

    std::mt19937 generator(seed);

    std::normal_distribution<double> normal(0.0, 1.0);

    const double dt = 1.0 / 252.0;

    paths.reserve(numberOfPaths);

    for (int i = 0; i < numberOfPaths; ++i)
    {
        std::vector<double> path;

        path.reserve(tradingDays + 1);

        double price = initialPrice;

        path.push_back(price);

        for (int day = 0; day < tradingDays; ++day)
        {
            double z = normal(generator);

            double exponent =
                annualLogDrift * dt +
                annualVolatility * std::sqrt(dt) * z;
           
            price = price * std::exp(exponent);

            path.push_back(price);
        }

        paths.push_back(path);
    }

    return paths;
}
