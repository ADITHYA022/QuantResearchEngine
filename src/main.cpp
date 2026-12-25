
#include <iostream>
#include <iomanip>
#include "CSVReader.hpp"
#include <vector>
#include <string>
#include <algorithm>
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

    return 0;
}
