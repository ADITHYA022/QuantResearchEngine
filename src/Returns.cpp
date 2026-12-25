#include "Returns.hpp"
#include <cmath>

std::vector<double> simpleReturns(
    const std::vector<MarketData>& records)
{
    std::vector<double> returns;

    if (records.size() < 2)
        return returns;

    returns.reserve(records.size() - 1);

    for (size_t i = 1; i < records.size(); i++)
    {
        double previousPrice = records[i - 1].close;
        double currentPrice = records[i].close;

        double result =
            (currentPrice - previousPrice) / previousPrice;

        returns.push_back(result);
    }

    return returns;
}
std::vector<double> logReturns(
    const std::vector<MarketData>& records)
{
    std::vector<double> returns;

    if (records.size() < 2)
        return returns;

    returns.reserve(records.size() - 1);

    for (size_t i = 1; i < records.size(); i++)
    {
        double previousPrice = records[i - 1].close;
        double currentPrice = records[i].close;

        if (previousPrice <= 0 || currentPrice <= 0)
            continue;

        double result = std::log(currentPrice / previousPrice);

        returns.push_back(result);
    }

    return returns;
}