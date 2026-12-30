
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <filesystem>

#include "CSVReader.hpp"
#include "Returns.hpp"
#include "Statistics.hpp"
#include "MovingAverage.hpp"
#include "Volatility.hpp"
#include "Regression.hpp"
#include "MonteCarlo.hpp"
#include "CSVExporter.hpp"

int main()
{
    std::cout << std::fixed << std::setprecision(6);

    // --------------------------------------------------
    // 1. LOAD HISTORICAL MARKET DATA
    // --------------------------------------------------

    CSVReader reader;
    std::vector<MarketData> records;

    std::vector<std::string> filenames =
    {
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2021-2022.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2022-2023.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2023-2024.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2024-2025.csv",
        "D:/QuantitativeModelToolkit/data/raw/nifty_50_2025-2026.csv"
    };

    for (const auto& filename : filenames)
    {
        std::vector<MarketData> dailyRecords =
            reader.readCSV(filename);

        records.insert(
            records.end(),
            dailyRecords.begin(),
            dailyRecords.end()
        );
    }

    // Sort records chronologically.
    std::sort(
        records.begin(),
        records.end(),
        [](const MarketData& a, const MarketData& b)
        {
            return convertDateToKey(a.date) <
                convertDateToKey(b.date);
        }
    );

    // Remove duplicate dates.
    records.erase(
        std::unique(
            records.begin(),
            records.end(),
            [](const MarketData& a, const MarketData& b)
            {
                return convertDateToKey(a.date) ==
                    convertDateToKey(b.date);
            }
        ),
        records.end()
    );

    // Validate loaded data before accessing records.
    if (records.empty())
    {
        std::cerr << "Error: No valid market data was loaded.\n";
        return 1;
    }

    std::cout << "\n========== MARKET DATA ==========\n";

    std::cout << "Total records loaded: "
        << records.size() << '\n';

    std::cout << "First trading date: "
        << records.front().date << '\n';

    std::cout << "Last trading date: "
        << records.back().date << '\n';

    std::cout << "First closing price: "
        << records.front().close << '\n';

    std::cout << "Latest closing price: "
        << records.back().close << '\n';


    // --------------------------------------------------
    // 2. CALCULATE RETURNS
    // --------------------------------------------------

    std::vector<double> simple =
        simpleReturns(records);

    std::vector<double> logarithmic =
        logReturns(records);

    // Reuse the already calculated log returns.
    const auto& dailyLogReturns = logarithmic;

    std::cout << "\n========== RETURN ANALYSIS ==========\n";

    std::cout << "Price records: "
        << records.size() << '\n';

    std::cout << "Simple returns calculated: "
        << simple.size() << '\n';

    std::cout << "Log returns calculated: "
        << logarithmic.size() << '\n';


    // --------------------------------------------------
    // 3. STATISTICAL ANALYSIS
    // --------------------------------------------------

    std::cout << "\n========== STATISTICAL ANALYSIS ==========\n";

    std::cout << "Mean of Simple Returns: "
        << calculateMean(simple) * 100 << "%\n";

    std::cout << "Mean of Log Returns: "
        << calculateMean(logarithmic) * 100 << "%\n";

    std::cout << "Variance of Simple Returns: "
        << calculateVariance(simple) << '\n';

    std::cout << "Variance of Log Returns: "
        << calculateVariance(logarithmic) << '\n';

    std::cout << "Standard Deviation of Simple Returns: "
        << calculateStdDev(simple) << '\n';

    std::cout << "Standard Deviation of Log Returns: "
        << calculateStdDev(logarithmic) << '\n';

    std::cout << "Annualised Volatility of Simple Returns: "
        << annualisedVolatility(simple) << '\n';

    std::cout << "Annualised Volatility of Log Returns: "
        << annualisedVolatility(logarithmic) << '\n';

    std::cout << "\nAnnualised Sharpe Ratio\n";

    std::cout << "Simple Returns: "
        << calculateSharpe(simple) << '\n';

    std::cout << "Log Returns: "
        << calculateSharpe(logarithmic) << '\n';

    std::cout << "Maximum Drawdown: "
        << calculateMaxDrawdown(records) * 100 << "%\n";

    std::cout << "Compounding of Simple Returns: "
        << calculateCompounding(simple) * 100 << "%\n";

    std::cout << "Compounding of Log Returns: "
        << calculateLogCompounding(logarithmic) * 100
        << "%\n";


    // --------------------------------------------------
    // 4. MOVING AVERAGES
    // --------------------------------------------------

    std::cout << "\n========== MOVING AVERAGES ==========\n";

    const std::size_t smaWindow = 20;

    std::vector<double> smaValues =
        calculateSMA(records, smaWindow);

    std::vector<double> emaValues =
        calculateEMA(records, smaWindow);

    std::cout << "SMA Window: "
        << smaWindow << '\n';

    std::cout << "SMA values calculated: "
        << smaValues.size() << '\n';

    std::cout << "EMA values calculated: "
        << emaValues.size() << '\n';

    std::cout << "\nFirst five SMA values:\n";

    for (std::size_t i = 0;
        i < std::min<std::size_t>(5, smaValues.size());
        ++i)
    {
        std::cout << smaValues[i] << '\n';
    }

    std::cout << "\nFirst five EMA values:\n";

    for (std::size_t i = 0;
        i < std::min<std::size_t>(5, emaValues.size());
        ++i)
    {
        std::cout << emaValues[i] << '\n';
    }


    // --------------------------------------------------
    // 5. EWMA VOLATILITY
    // --------------------------------------------------

    std::cout << "\n========== EWMA VOLATILITY ==========\n";

    const double lambda = 0.94;

    std::vector<double> ewmaVolatility =
        calculateEWMAVolatility(
            dailyLogReturns,
            lambda
        );

    std::cout << "Lambda: "
        << lambda << '\n';

    std::cout << "EWMA values calculated: "
        << ewmaVolatility.size() << '\n';

    std::cout << "\nFirst five EWMA volatility values:\n";

    for (std::size_t i = 0;
        i < std::min<std::size_t>(5, ewmaVolatility.size());
        ++i)
    {
        std::cout << ewmaVolatility[i] * 100 << "%\n";
    }


    // --------------------------------------------------
    // 6. LINEAR REGRESSION
    // --------------------------------------------------

    std::cout << "\n========== LINEAR REGRESSION ==========\n";

    std::vector<double> x;
    std::vector<double> y;

    x.reserve(records.size());
    y.reserve(records.size());

    for (std::size_t i = 0; i < records.size(); ++i)
    {
        x.push_back(static_cast<double>(i));
        y.push_back(std::log(records[i].close));
    }

    RegressionResult regression =
        calculateLinearRegression(x, y);

    std::cout << "Slope: "
        << regression.slope << '\n';

    std::cout << "Intercept: "
        << regression.intercept << '\n';

    std::cout << "R-squared: "
        << regression.rSquared << '\n';

    std::cout << "Approximate fitted daily growth: "
        << (std::exp(regression.slope) - 1.0) * 100
        << "%\n";


    // --------------------------------------------------
    // 7. ROLLING REGRESSION
    // --------------------------------------------------

    std::cout << "\n========== ROLLING REGRESSION ==========\n";

    const std::size_t regressionWindow = 60;

    std::vector<RegressionResult> rollingResults =
        calculateRollingRegression(
            x,
            y,
            regressionWindow
        );

    std::cout << "Rolling window: "
        << regressionWindow << '\n';

    std::cout << "Rolling regression results: "
        << rollingResults.size() << '\n';

    std::cout << "\nFirst five rolling regression results:\n";

    for (std::size_t i = 0;
        i < std::min<std::size_t>(5, rollingResults.size());
        ++i)
    {
        std::cout << "Window " << i + 1
            << " | Slope: "
            << rollingResults[i].slope
            << " | R-squared: "
            << rollingResults[i].rSquared
            << '\n';
    }


    // --------------------------------------------------
    // 8. MONTE CARLO SIMULATION
    // --------------------------------------------------

    std::cout << "\n========== MONTE CARLO SIMULATION ==========\n";

    const double initialPrice = records.back().close;

    const double annualLogDrift =
        calculateMean(logarithmic) * 252.0;

    const double annualVolatility =
        annualisedVolatility(logarithmic);

    const int tradingDays = 252;
    const int numberOfPaths = 1000;
    const unsigned int seed = 42;

    std::vector<std::vector<double>> paths =
        simulateMonteCarlo(
            initialPrice,
            annualLogDrift,
            annualVolatility,
            tradingDays,
            numberOfPaths,
            seed
        );

    std::vector<double> finalPrices;

    finalPrices.reserve(paths.size());

    for (const auto& path : paths)
    {
        if (!path.empty())
        {
            finalPrices.push_back(path.back());
        }
    }

    std::cout << "Simulation paths: "
        << paths.size() << '\n';

    std::cout << "Days per path: "
        << tradingDays << '\n';

    std::cout << "Initial index level: "
        << initialPrice << '\n';

    if (!finalPrices.empty())
    {
        const double meanFinalPrice =
            calculateMean(finalPrices);

        const auto minMax =
            std::minmax_element(
                finalPrices.begin(),
                finalPrices.end()
            );

        std::sort(
            finalPrices.begin(),
            finalPrices.end()
        );

        const std::size_t middle =
            finalPrices.size() / 2;

        double medianFinalPrice;

        if (finalPrices.size() % 2 == 0)
        {
            medianFinalPrice =
                (finalPrices[middle - 1] +
                    finalPrices[middle]) / 2.0;
        }
        else
        {
            medianFinalPrice = finalPrices[middle];
        }

        std::size_t belowInitial = 0;

        for (double price : finalPrices)
        {
            if (price < initialPrice)
            {
                ++belowInitial;
            }
        }

        const double probabilityBelow =
            static_cast<double>(belowInitial) /
            finalPrices.size() * 100.0;

        std::cout << "Mean final level: "
            << meanFinalPrice << '\n';

        std::cout << "Minimum final level: "
            << *minMax.first << '\n';

        std::cout << "Maximum final level: "
            << *minMax.second << '\n';

        std::cout << "Median final level: "
            << medianFinalPrice << '\n';

        std::cout << "Probability of ending below initial level: "
            << probabilityBelow << "%\n";
    }
    else
    {
        std::cerr << "Monte Carlo simulation produced no valid paths.\n";
    }


    // --------------------------------------------------
    // 9. EXPORT ANALYSIS RESULTS TO CSV
    // --------------------------------------------------

    std::cout << "\n========== CSV EXPORT ==========\n";

    const std::string outputDirectory =
        "D:/QuantitativeModelToolkit/data/processed";

    std::filesystem::create_directories(outputDirectory);

    const bool historicalExport =
        exportHistoricalAnalysis(
            records,
            simple,
            logarithmic,
            outputDirectory + "/historical_analysis.csv"
        );

    const bool movingAverageExport =
        exportMovingAverages(
            records,
            smaValues,
            emaValues,
            smaWindow,
            outputDirectory + "/moving_averages.csv"
        );

    const bool volatilityExport =
        exportVolatility(
            records,
            dailyLogReturns,
            ewmaVolatility,
            outputDirectory + "/volatility.csv"
        );

    const bool regressionExport =
        exportRegression(
            records,
            rollingResults,
            regressionWindow,
            outputDirectory + "/regression.csv"
        );

    bool monteCarloExport = false;

    if (!paths.empty())
    {
        monteCarloExport =
            exportMonteCarlo(
                paths,
                outputDirectory + "/monte_carlo.csv"
            );
    }

    std::cout << "Historical analysis: "
        << (historicalExport ? "Exported" : "Failed")
        << '\n';

    std::cout << "Moving averages: "
        << (movingAverageExport ? "Exported" : "Failed")
        << '\n';

    std::cout << "Volatility: "
        << (volatilityExport ? "Exported" : "Failed")
        << '\n';

    std::cout << "Rolling regression: "
        << (regressionExport ? "Exported" : "Failed")
        << '\n';

    std::cout << "Monte Carlo paths: "
        << (monteCarloExport ? "Exported" : "Failed")
        << '\n';

    std::cout << "\nOutput directory: "
        << outputDirectory << '\n';

    std::cout << "\n========== ANALYSIS COMPLETE ==========\n";

    return 0;
}
