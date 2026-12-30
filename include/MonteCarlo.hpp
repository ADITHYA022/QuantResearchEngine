
#pragma once

#include <vector>

std::vector<std::vector<double>> simulateMonteCarlo(
    double initialPrice,
    double annualLogDrift,
    double annualVolatility,
    int tradingDays,
    int numberOfPaths,
    unsigned int seed
);
