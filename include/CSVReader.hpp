#pragma once

#include "MarketData.hpp"
#include <vector>
#include <string>

class CSVReader
{
public:
    std::vector<MarketData> readCSV(const std::string& filename);
};

int convertDateToKey(const std::string& date);