#pragma once
#include <vector>

#include "MarketData.hpp"

std::vector<double> calculateSMA(
    const std::vector<MarketData>& records,
    std::size_t window
);

std::vector<double> calculateEMA(
    const std::vector<MarketData>& records,
    std::size_t window
);