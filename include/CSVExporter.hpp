
#pragma once

#include "MarketData.hpp"
#include "Regression.hpp"

#include <string>
#include <vector>

bool exportHistoricalAnalysis(
    const std::vector<MarketData>& records,
    const std::vector<double>& simpleReturns,
    const std::vector<double>& logReturns,
    const std::string& filename
);

bool exportMovingAverages(
    const std::vector<MarketData>& records,
    const std::vector<double>& sma,
    const std::vector<double>& ema,
    std::size_t smaWindow,
    const std::string& filename
);

bool exportVolatility(
    const std::vector<MarketData>& records,
    const std::vector<double>& logReturns,
    const std::vector<double>& ewma,
    const std::string& filename
);

bool exportRegression(
    const std::vector<MarketData>& records,
    const std::vector<RegressionResult>& results,
    std::size_t window,
    const std::string& filename
);

bool exportMonteCarlo(
    const std::vector<std::vector<double>>& paths,
    const std::string& filename
);
