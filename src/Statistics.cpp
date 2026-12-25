#include "Statistics.hpp"
#include <cstddef>
#include <cmath>

double calculateMean(
    const std::vector<double>& values
)
{
    if (values.empty())
        return 0.0;

    double sum = 0.0;

    for (double value : values)
    {
        sum += value;
    }

    return sum / values.size();
}

double calculateVariance(
    const std::vector<double>& values
)
{
    if (values.empty())
        return 0.0;

    double mean = calculateMean(values);
    double sumSquaredDiff = 0.0;

    for (double value : values)
    {
        double difference = value - mean;
        sumSquaredDiff += difference * difference;
    }

    return sumSquaredDiff / values.size();
}

double calculateStdDev(
    const std::vector<double>& values
) {
	if (values.empty())
		return 0.0;

	return std::sqrt(calculateVariance(values));
}
double annualisedVolatility(
    const std::vector<double>& returns
)
{
    if (returns.empty())
        return 0.0;

    return calculateStdDev(returns) * std::sqrt(252.0);
}

double calculateSharpe(
    const std::vector<double>& returns,
    double riskFreeRate
)
{
    if (returns.empty())
        return 0.0;

    double dailyRiskFreeRate =
        std::pow(1.0 + riskFreeRate, 1.0 / 252.0) - 1.0;

    double meanReturn = calculateMean(returns);
    double stdDevReturn = calculateStdDev(returns);

    if (stdDevReturn == 0.0)
        return 0.0;

    return ((meanReturn - dailyRiskFreeRate) / stdDevReturn)
        * std::sqrt(252.0);
}

double calculateMaxDrawdown(
    const std::vector<MarketData>& records
) {
	if (records.empty())
		return 0.0;
	double peak = records[0].close;
	double maxDrawdown = 0.0;
	for (const auto& record : records)
	{
		if (record.close > peak)
		{
			peak = record.close;
		}
		double drawdown = (record.close  - peak) / peak;
		if (drawdown < maxDrawdown)
		{
			maxDrawdown = drawdown;
		}
	}
	return maxDrawdown;
}

double calculateCompounding(
    const std::vector<double>& returns
) {
    if (returns.empty())
        return 0.0;

    double growth = 1.0;
    for (double value : returns) {
        growth *= (1.0 + value);
    }

    return growth - 1.0;
}

double calculateLogSum(
    const std::vector<double>& returns
)
{
    double sum = 0.0;

    for (double value : returns)
        sum += value;

    return sum;
}

double calculateLogCompounding(
	const std::vector<double>& logReturns
) {
	if (logReturns.empty())
		return 0.0;
	double sum = calculateLogSum(logReturns);
	return std::exp(sum) - 1.0;
}