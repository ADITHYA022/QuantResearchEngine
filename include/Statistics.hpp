#pragma once
#include "MarketData.hpp"
#include <vector>

double calculateMean(
    const std::vector<double>& values
);

double calculateVariance(
    const std::vector<double>& values
);

double calculateStdDev(
    const std::vector<double>& values
);

double annualisedVolatility(
    const std::vector<double>& returns
);

double calculateSharpe(
    const std::vector<double>& returns,
    double riskFreeRate = 0.0
);

double calculateMaxDrawdown(
    const std::vector<MarketData>& records
);

double calculateCompounding(
    const std::vector<double>& returns
);
double calculateLogSum(
    const std::vector<double>& returns
);
double calculateLogCompounding(
    const std::vector<double>& logReturns
);