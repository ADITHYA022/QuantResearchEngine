#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

#include "CSVReader.hpp"
#include "Returns.hpp"
#include "Statistics.hpp"
#include "MovingAverage.hpp"
#include "Volatility.hpp"
#include "Regression.hpp"


int convertDateToKey(const std::string& date);

int main()
{
    std::cout << "Quantitative Model Toolkit\n";


    CSVReader reader;

    std::vector<MarketData> records;

    std::vector<std::string> files = {
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2021-2022.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2022-2023.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2023-2024.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2024-2025.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2025-2026.csv"
    };

    for (const auto& filename : files)
    {
        auto yearlyRecords = reader.readCSV(filename);

        records.insert(
            records.end(),
            yearlyRecords.begin(),
            yearlyRecords.end()
        );
    }

    

    std::sort(
        records.begin(),
        records.end(),
        [](const MarketData& a, const MarketData& b)
        {
            return convertDateToKey(a.date) <
                convertDateToKey(b.date);
        }
    );
  
    auto last = std::unique(
        records.begin(),
        records.end(),
        [](const MarketData& a, const MarketData& b)
        {
            return a.date == b.date;
        }
    );

    records.erase(last, records.end());

    std::cout << "Total records loaded: "
        << records.size() << '\n';
    std::cout << "First trading date: " << records[0].date << '\n';
    std::cout << "Last trading date: " << records[records.size() - 1].date << '\n';
	std::cout << "First closing price: " << records[0].close << '\n';
    std::cout << "Latest closing price: " << records[records.size() - 1].close << '\n';

    auto simple = simpleReturns(records);
    auto logarithmic = logReturns(records);

    std::cout << "\nReturn Analysis\n";

    std::cout << "Price records: "
        << records.size() << '\n';

    std::cout << "Simple returns calculated: "
        << simple.size() << '\n';

    std::cout << "Log returns calculated: "
        << logarithmic.size() << '\n';


	auto SimpleMean = calculateMean(simple);
    auto LogMean = calculateMean(logarithmic);


	std::cout << "\nMean of Simple Returns: "
		<< SimpleMean * 100 << "%\n";
	std::cout << "\nMean of Log Returns: "
		<< LogMean * 100 << "%\n";

	auto SimpleVariance = calculateVariance(simple);
	auto LogVariance = calculateVariance(logarithmic);

	std::cout << "\nVariance of Simple Returns: "
		<< SimpleVariance << '\n';
	std::cout << "\nVariance of Log Returns: " 
        << LogVariance << '\n';

	auto SimpleStdDev = calculateStdDev(simple);
	auto LogStdDev = calculateStdDev(logarithmic);

	std::cout << "\nStandard Deviation of Simple Returns: "
		<< SimpleStdDev << '\n';
    std::cout << "\nStandard Deviation of Log Returns: "
        << LogStdDev << '\n';
       
	auto SimpleAnnualisedVolatility = annualisedVolatility(simple);
	auto LogAnnualisedVolatility = annualisedVolatility(logarithmic);

	std::cout << "\nAnnualised Volatility of Simple Returns: "
		<< SimpleAnnualisedVolatility << '\n';
	std::cout << "\nAnnualised Volatility of Log Returns: "
		<< LogAnnualisedVolatility << '\n';

    double simpleSharpe = calculateSharpe(simple, 0.0);
    double logSharpe = calculateSharpe(logarithmic, 0.0);

    std::cout << "\nAnnualised Sharpe Ratio\n";

    std::cout << "Simple Returns: "
        << simpleSharpe << '\n';

    std::cout << "Log Returns: "
        << logSharpe << '\n';

    double maxDrawdown = calculateMaxDrawdown(records);

    std::cout << "\nMaximum Drawdown: "
        << maxDrawdown * 100 << "%\n";

	double simpleCompounding = calculateCompounding(simple);
	double logCompounding = calculateLogCompounding(logarithmic);
	

	std::cout << "\nCompounding of Simple Returns: "
		<< simpleCompounding * 100 << "%\n";
	std::cout << "\nCompounding of Log Returns: "
		<< logCompounding * 100 << "%\n";


    std::cout << "\nSimple Moving Average (SMA) Calculation\n";

    auto smaValues = calculateSMA(records, 20);

    std::cout << "Total SMA values: "
        << smaValues.size() << '\n';

    std::cout << "First five SMA values:\n";

    for (std::size_t i = 0;
        i < 5 && i < smaValues.size();
        ++i)
    {
        std::cout << smaValues[i] << '\n';
    }

	std::cout << "\nExponential Moving Average (EMA) Calculation\n";
	auto emaValues = calculateEMA(records, 20);
	std::cout << "Total EMA values: "
		<< emaValues.size() << '\n';
    for (std::size_t i = 0;
        i < 5 && i < emaValues.size();
        ++i)
    {
        std::cout << emaValues[i] << '\n';
    }

    std::cout << "\nEWMA Volatility Analysis\n";

    auto dailyLogReturns = logReturns(records);

    auto ewmaVolatility =
        calculateEWMAVolatility(dailyLogReturns, 0.94);

    std::cout << "Total EWMA volatility values: "
        << ewmaVolatility.size() << '\n';

    std::cout << "First five daily volatility estimates:\n";

    for (std::size_t i = 0; i < 5 && i < ewmaVolatility.size(); ++i)
    {
        std::cout << ewmaVolatility[i] * 100.0 << "%\n";
    }

    std::vector<double> x;
    std::vector<double> y;

    for (std::size_t i = 0; i < records.size(); ++i)
    {
        x.push_back(static_cast<double>(i));
        y.push_back(std::log(records[i].close));
    }

    RegressionResult regression =
        calculateLinearRegression(x, y);

    std::cout << "\nLinear Regression Analysis\n";

    std::cout << "Slope: " << regression.slope << '\n';
    std::cout << "Intercept: " << regression.intercept << '\n';
    std::cout << "R-squared: " << regression.rSquared << '\n';

    std::cout << "\nRolling Regression Analysis\n";

    auto rollingResults =
        calculateRollingRegression(x, y, 60);

    std::cout << "Total rolling windows: "
        << rollingResults.size() << '\n';

    std::cout << "\nFirst five rolling results:\n";

    for (std::size_t i = 0;
        i < 5 && i < rollingResults.size();
        ++i)
    {
        std::cout << "Window " << i + 1
            << " | Slope: " << rollingResults[i].slope
            << " | R-squared: " << rollingResults[i].rSquared
            << '\n';
    }

    return 0;
}
