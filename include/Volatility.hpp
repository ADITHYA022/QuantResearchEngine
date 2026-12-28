#pragma once

#include <vector>

std::vector<double> calculateEWMAVolatility(
    const std::vector<double>& logReturns,
    double lambda = 0.94
);