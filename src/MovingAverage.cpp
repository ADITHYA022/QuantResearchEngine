#include "MovingAverage.hpp"

#include <vector>

std::vector<double> calculateSMA(
    const std::vector<MarketData>& records,
    std::size_t window
) {
	std::vector<double> smaValues = {};
	if (window == 0 || records.size() < window)
		return smaValues;
	smaValues.reserve(records.size() - window + 1);
	for (std::size_t i = 0; i <= records.size() - window; ++i) {
		double sum = 0.0;
		for (std::size_t j = i; j < i + window; ++j) {
			sum += records[j].close;
		}
		smaValues.push_back(sum / window);
	}

	return smaValues;
}

std::vector<double> calculateEMA(
    const std::vector<MarketData>& records,
    std::size_t window
) {
    std::vector<double> emaValues;

    if (records.empty() || window == 0)
        return emaValues;

    emaValues.resize(records.size());

    double alpha = 2.0 / (window + 1.0);

    emaValues[0] = records[0].close;

    for (std::size_t i = 1; i < records.size(); ++i) {
        emaValues[i] =
            alpha * records[i].close +
            (1.0 - alpha) * emaValues[i - 1];
    }

    return emaValues;
}