
#pragma once

#include <string>

struct MarketData
{
    std::string indexName;
    std::string date;

    double open;
    double high;
    double low;
    double close;
};
