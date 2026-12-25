
#include "CSVReader.hpp"


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::string removeQuotes(const std::string& value)
{
    if (value.size() >= 2 &&
        value.front() == '"' &&
        value.back() == '"')
    {
        return value.substr(1, value.size() - 2);
    }

    return value;
}

int convertDateToKey(const std::string& date)
{
    int day = std::stoi(date.substr(0, 2));

    std::string monthName = date.substr(3, 3);

    int year = std::stoi(date.substr(7, 4));

    int month = 0;

    if (monthName == "Jan") month = 1;
    else if (monthName == "Feb") month = 2;
    else if (monthName == "Mar") month = 3;
    else if (monthName == "Apr") month = 4;
    else if (monthName == "May") month = 5;
    else if (monthName == "Jun") month = 6;
    else if (monthName == "Jul") month = 7;
    else if (monthName == "Aug") month = 8;
    else if (monthName == "Sep") month = 9;
    else if (monthName == "Oct") month = 10;
    else if (monthName == "Nov") month = 11;
    else if (monthName == "Dec") month = 12;

    return year * 10000 + month * 100 + day;
}

std::vector<MarketData> CSVReader::readCSV(const std::string& filename)
{
    std::vector<MarketData> records;

    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cout << "Error: Could not open file!\n";
        return records;
    }

    std::string line;

    // Skip the CSV header
    std::getline(file, line);

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::vector<std::string> columns;
        std::string column;

        while (std::getline(ss, column, ','))
        {
            columns.push_back(removeQuotes(column));
        }

        if (columns.size() != 6)
        {
            std::cout << "Skipping invalid row\n";
            continue;
        }

        MarketData record;

        record.indexName = columns[0];
        record.date = columns[1];

        record.open = std::stod(columns[2]);
        record.high = std::stod(columns[3]);
        record.low = std::stod(columns[4]);
        record.close = std::stod(columns[5]);

        records.push_back(record);
    }


    return records;
}
