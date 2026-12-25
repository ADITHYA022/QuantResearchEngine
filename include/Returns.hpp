#pragma once

#include "MarketData.hpp"
#include <vector>

std::vector<double> simpleReturns(
    const std::vector<MarketData>& records
);

std::vector<double> logReturns(
    const std::vector<MarketData>& records
);