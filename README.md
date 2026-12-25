# QuantResearchEngine

A C++ quantitative research platform for financial modelling, trading strategy development, historical backtesting, and parameter optimisation.

## Overview

QuantResearchEngine is a modular C++ project designed to explore the foundations of quantitative finance and systematic trading.

The project follows a progressive development approach, starting with financial data processing and quantitative models before expanding into strategy development, historical backtesting, and optimisation.

## Project Roadmap

| Phase | Focus | Status |
|---|---|---|
| Week 1 | Quantitative models and financial data analysis | In progress |
| Week 2 | Trading strategy development | Planned |
| Week 3 | Historical backtesting engine | Planned |
| Week 4 | Strategy parameter optimisation | Planned |

## Week 1 — Quantitative Model Toolkit

The first phase focuses on building the foundation for quantitative analysis.

### Current features

- Loading historical NIFTY 50 data from CSV files.
- Parsing OHLC market data.
- Combining multiple annual datasets.
- Validating basic OHLC constraints.
- Converting dates into sortable numeric keys.
- Sorting market records chronologically.
- Detecting and removing duplicate dates.
- Displaying dataset summaries.

### Planned models

- Simple and logarithmic returns.
- Mean, variance and standard deviation.
- Annualised volatility.
- Sharpe ratio.
- Maximum drawdown.
- Simple and exponential moving averages.
- Linear regression and trend analysis.
- Monte Carlo simulation.

## Technology Stack

- **Language:** C++17
- **Compiler:** MSVC
- **IDE:** Visual Studio
- **Build system:** CMake
- **Version control:** Git and GitHub
- **Dataset:** Historical NIFTY 50 market data

## Project Structure

```text
QuantResearchEngine/
├── data/
│   ├── raw/
│   └── processed/
├── include/
├── src/
├── tests/
├── reports/
├── CMakeLists.txt
├── CMakePresets.json
├── .gitignore
└── README.md
```

## Dataset

The project uses historical daily NIFTY 50 OHLC data.

Raw CSV files are not included in this repository. Obtain the historical data from the official [NSE Indices website](https://www.niftyindices.com/reports/historical-data).

Expected CSV columns:

```text
Index Name, Date, Open, High, Low, Close
```

Place the downloaded files in `data/raw/` using the filenames configured in the application.

## Building the Project

Requirements:

- Visual Studio with C++ desktop development tools.
- CMake support.
- A compatible MSVC compiler.

Open the project folder in Visual Studio and build the `QuantToolkit` target using the configured CMake preset.

## Development Goals

The long-term goal is to build a modular quantitative research system that can:

1. Process and analyse historical market data.
2. Implement mathematical and statistical financial models.
3. Develop systematic trading strategies.
4. Simulate historical strategy performance.
5. Evaluate and optimise strategy parameters.

## Disclaimer

This project is intended for educational and research purposes. Backtested results do not guarantee future performance.