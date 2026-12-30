
#include "CSVExporter.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>

namespace
{
    std::string escapeCSV(const std::string& value)
    {
        std::string result = "\"";

        for (char ch : value)
        {
            if (ch == '"')
                result += "\"\"";
            else
                result += ch;
        }

        result += "\"";
        return result;
    }

    bool openOutputFile(
        std::ofstream& file,
        const std::string& filename)
    {
        file.open(filename);

        if (!file.is_open())
        {
            return false;
        }

        file << std::fixed << std::setprecision(8);
        return true;
    }
}

bool exportHistoricalAnalysis(
    const std::vector<MarketData>& records,
    const std::vector<double>& simpleReturns,
    const std::vector<double>& logReturns,
    const std::string& filename)
{
    std::ofstream file;

    if (!openOutputFile(file, filename))
        return false;

    file << "Date,Close,SimpleReturn,LogReturn\n";

    for (std::size_t i = 0; i < records.size(); ++i)
    {
        file << escapeCSV(records[i].date) << ","
            << records[i].close << ",";

        if (i > 0 && i - 1 < simpleReturns.size())
            file << simpleReturns[i - 1];

        file << ",";

        if (i > 0 && i - 1 < logReturns.size())
            file << logReturns[i - 1];

        file << '\n';
    }

    return file.good();
}

bool exportMovingAverages(
    const std::vector<MarketData>& records,
    const std::vector<double>& sma,
    const std::vector<double>& ema,
    std::size_t smaWindow,
    const std::string& filename)
{
    if (smaWindow == 0)
        return false;
    std::ofstream file;

    if (!openOutputFile(file, filename))
        return false;

    file << "Date,Close,SMA,EMA\n";

    for (std::size_t i = 0; i < records.size(); ++i)
    {
        file << escapeCSV(records[i].date)
            << "," << records[i].close << ",";

        if (i >= smaWindow - 1 &&
            i - (smaWindow - 1) < sma.size())
        {
            file << sma[i - (smaWindow - 1)];
        }

        file << ",";

        if (i < ema.size())
            file << ema[i];

        file << '\n';
    }

    return file.good();
}

bool exportVolatility(
    const std::vector<MarketData>& records,
    const std::vector<double>& logReturns,
    const std::vector<double>& ewma,
    const std::string& filename)
{
    std::ofstream file;

    if (!openOutputFile(file, filename))
        return false;

    file << "Date,LogReturn,EWMA_Volatility\n";

    for (std::size_t i = 1; i < records.size(); ++i)
    {
        file << escapeCSV(records[i].date) << ",";

        if (i - 1 < logReturns.size())
            file << logReturns[i - 1];

        file << ",";

        if (i - 1 < ewma.size())
            file << ewma[i - 1];

        file << '\n';
    }

    return file.good();
}

bool exportRegression(
    const std::vector<MarketData>& records,
    const std::vector<RegressionResult>& results,
    std::size_t window,
    const std::string& filename)
{
    std::ofstream file;

    if (!openOutputFile(file, filename))
        return false;

    file << "Window,StartDate,EndDate,Slope,Intercept,R2\n";

    for (std::size_t i = 0; i < results.size(); ++i)
    {
        if (window == 0 || i + window > records.size())
            break;

        file << (i + 1) << ","
            << escapeCSV(records[i].date) << ","
            << escapeCSV(records[i + window - 1].date) << ","
            << results[i].slope << ","
            << results[i].intercept << ","
            << results[i].rSquared << '\n';
    }

    return file.good();
}

bool exportMonteCarlo(
    const std::vector<std::vector<double>>& paths,
    const std::string& filename)
{
    std::ofstream file;

    if (!openOutputFile(file, filename))
        return false;

    file << "Simulation,Day,IndexLevel\n";

    for (std::size_t i = 0; i < paths.size(); ++i)
    {
        for (std::size_t day = 0; day < paths[i].size(); ++day)
        {
            file << (i + 1) << ","
                << day << ","
                << paths[i][day] << '\n';
        }
    }

    return file.good();
}
