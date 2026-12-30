# QuantResearchEngine

**A C++ Quantitative Research and Modelling Engine**

QuantResearchEngine is a C++ quantitative research project designed to analyse historical financial market data, implement statistical and mathematical models, evaluate market behaviour, and simulate possible future market scenarios.

The project currently uses historical NIFTY 50 index data to implement and evaluate quantitative models. Its long-term objective is to develop a modular research framework supporting quantitative strategy development, historical backtesting, and parameter optimisation.

> **Current Status:** Market-data processing, return analysis, statistical models, moving averages, volatility estimation, regression analysis, and Monte Carlo simulation have been implemented. Data exports, visualisation, expanded testing, strategy research, backtesting, and optimisation are planned extensions.

---

## 1. Project Overview

QuantResearchEngine explores how quantitative financial models can be implemented using C++.

It combines financial mathematics, statistical techniques, numerical computation, and software engineering to process historical market observations and extract useful quantitative information.

The current engine focuses on:

- Historical market-return analysis.
- Statistical and risk measurements.
- Moving-average calculations.
- Volatility estimation.
- Linear and rolling regression.
- Monte Carlo scenario simulation.

The emphasis is on understanding the mathematical foundations of each model and implementing the calculations as reusable C++ modules.

## 2. Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Quantitative model implementation and numerical computation |
| CMake | Project configuration and build management |
| Microsoft Visual C++ (MSVC) | C++ compiler |
| Python and Matplotlib | Planned data visualisation |
| CSV | Historical data and planned result exports |
| Git and GitHub | Version control |

## 3. Dataset

The project uses historical NIFTY 50 index data obtained from NSE Indices.

**Official data source:** [NSE Indices – Historical Data](https://www.niftyindices.com/reports/historical-data)

### Dataset Configuration

| Attribute | Details |
|---|---|
| Instrument | NIFTY 50 Index |
| Data frequency | Daily |
| Historical period | 27 December 2021 – 24 December 2026 |
| Total observations | 1,240 |
| First recorded close | 17,086.2 |
| Latest recorded close | 25,280.4 |
| Data fields | Index Name, Date, Open, High, Low, Close |
| File format | CSV |

### Downloading the Dataset

To obtain the historical data:

1. Visit the [NSE Indices Historical Data page](https://www.niftyindices.com/reports/historical-data).
2. Navigate to Historical Index Data.
3. Select the relevant index category and NIFTY 50.
4. Select the required historical date range.
5. Submit the request and download the available CSV data.
6. Place the downloaded files inside the project's `data/raw/` directory.

### Local Dataset Structure

```text
QuantResearchEngine/
│
└── data/
    └── raw/
        ├── nifty_50_2021-2022.csv
        ├── nifty_50_2022-2023.csv
        ├── nifty_50_2023-2024.csv
        ├── nifty_50_2024-2025.csv
        └── nifty_50_2025-2026.csv
```

The filenames above illustrate the expected organisation; use the actual filenames configured in the program.

**Note:** The historical CSV files are excluded from the Git repository through `.gitignore`. Users must download and configure the data locally. Index values represent index points, not the direct price of an individual security.

## 4. Implemented Quantitative Models

### 4.1 Market Data Processing

Implemented capabilities:

- CSV file loading and parsing.
- Conversion of dates into sortable numeric keys.
- Chronological sorting of market observations.
- Duplicate-date removal.
- Basic OHLC data validation.

### 4.2 Return Analysis

**Simple Returns**

Calculates percentage price changes between consecutive observations.

$$
R_t = \frac{P_t-P_{t-1}}{P_{t-1}}
$$

**Logarithmic Returns**

Calculates continuously compounded returns.

$$
r_t = \ln\left(\frac{P_t}{P_{t-1}}\right)
$$

Both return representations are implemented and used in subsequent statistical calculations.

### 4.3 Statistical and Risk Analysis

Implemented calculations:

- Arithmetic mean.
- Population variance.
- Standard deviation.
- Annualised volatility.
- Annualised Sharpe ratio.
- Maximum drawdown.
- Cumulative return through compounding.

**Annualised Volatility**

$$
\sigma_{\text{annual}} = \sigma_{\text{daily}}\sqrt{252}
$$

**Sharpe Ratio**

$$
Sharpe = \frac{R_p-R_f}{\sigma_p}
$$

The implementation converts the annual risk-free rate into a daily rate before calculating the annualised Sharpe ratio.

**Maximum Drawdown**

$$
DD_t = \frac{P_t-\text{Peak}_t}{\text{Peak}_t}
$$

The maximum drawdown is the lowest drawdown observed across the historical period.

Annualisation assumes 252 trading days per year. The current Sharpe ratio uses a zero annual risk-free rate unless another rate is supplied.

### 4.4 Moving Averages

**Simple Moving Average (SMA)**

$$
SMA_t = \frac{1}{n}\sum_{i=0}^{n-1}P_{t-i}
$$

**Exponential Moving Average (EMA)**

$$
EMA_t = \alpha P_t+(1-\alpha)EMA_{t-1}
$$

Where:

$$
\alpha = \frac{2}{n+1}
$$

The current EMA implementation uses the first closing price as its initial value.

### 4.5 EWMA Volatility

Implements exponentially weighted moving variance and volatility estimation.

$$
\sigma_t^2 = \lambda\sigma_{t-1}^2+(1-\lambda)r_t^2
$$

Daily volatility is calculated as:

$$
\sigma_t = \sqrt{\sigma_t^2}
$$

The default decay factor is $\lambda=0.94$.

### 4.6 Linear Regression

Implements ordinary least-squares linear regression using trading-day index as the independent variable and the logarithm of the closing index level as the dependent variable.

The regression equation is:

$$
y = a+bx
$$

Slope:

$$
b = \frac{\sum_{i=1}^{n}(x_i-\bar{x})(y_i-\bar{y})}
{\sum_{i=1}^{n}(x_i-\bar{x})^2}
$$

Intercept:

$$
a = \bar{y}-b\bar{x}
$$

The implementation calculates slope, intercept, and the coefficient of determination ($R^2$).

### 4.7 Rolling Linear Regression

Applies linear regression over successive fixed-size windows to examine how local fitted trends change over time.

The current implementation uses a 60-observation window and calculates 1,181 rolling regression results from the 1,240 observations.

### 4.8 Monte Carlo Simulation using Geometric Brownian Motion

Implements Monte Carlo price-path simulation using a Geometric Brownian Motion framework.

$$
S_{t+\Delta t}
=
S_t\exp\left(
g\Delta t+\sigma\sqrt{\Delta t}Z
\right)
$$

Where:

- $S_t$ = Current simulated index level.
- $g$ = Annualised historical mean log-return.
- $\sigma$ = Annualised historical volatility.
- $\Delta t$ = Time step.
- $Z$ = Standard normally distributed random variable.

The implementation uses:

- `std::mt19937` random-number generator.
- `std::normal_distribution<double>`.
- A fixed random seed for reproducibility.
- 252 trading-day simulation horizon.
- 1,000 simulation paths.

## 5. Current Model Results

The following results were obtained from the current implementation using the available NIFTY 50 dataset.

### 5.1 Return and Risk Statistics

| Metric | Result |
|---|---:|
| Mean daily simple return | 0.0354146% |
| Mean daily log return | 0.0316187% |
| Simple-return standard deviation | 0.870004% |
| Log-return standard deviation | 0.871064% |
| Annualised simple-return volatility | 13.8109% |
| Annualised log-return volatility | 13.8277% |
| Sharpe ratio (simple returns) | 0.646191 |
| Sharpe ratio (log returns) | 0.576227 |
| Maximum drawdown | -16.4659% |
| Cumulative return | 47.9576% |

The cumulative return calculated using simple-return compounding and log-return compounding is approximately 47.9576% in both cases.

### 5.2 Moving Average and Volatility Results

| Model | Configuration | Output |
|---|---|---:|
| SMA | 20 observations | 1,221 values |
| EMA | Current implementation | 1,240 values |
| EWMA volatility | $\lambda=0.94$ | 1,239 values |

### 5.3 Regression Results

**Full-period linear regression**

| Metric | Result |
|---|---:|
| Slope | 0.000385602 |
| Intercept | 9.73361 |
| $R^2$ | 0.799649 |

**Rolling regression**

| Metric | Result |
|---|---:|
| Window size | 60 observations |
| Number of windows | 1,181 |
| First window slope | -0.00122219 |
| First window $R^2$ | 0.424706 |

### 5.4 Monte Carlo Simulation Results

**Simulation Configuration**

| Parameter | Value |
|---|---:|
| Initial index level | 25,280.4 |
| Simulation paths | 1,000 |
| Simulation horizon | 252 trading days |
| Random seed | 42 |

**Simulation Outcomes**

| Metric | Result |
|---|---:|
| Mean final index level | 27,789.1 |
| Median final index level | 27,631.8 |
| Minimum final index level | 17,676.8 |
| Maximum final index level | 44,500.4 |
| Paths ending below initial level | 26.9% |

These are simulated outcomes generated under the model's assumptions. They are not guaranteed future prices, market forecasts, or measured real-world probabilities.

## 6. Project Architecture

The project uses separate header and source files to keep the individual components modular.

```text
QuantResearchEngine/
│
├── data/
│   └── raw/
│
├── include/
│   ├── MarketData.hpp
│   ├── CSVReader.hpp
│   ├── Returns.hpp
│   ├── Statistics.hpp
│   ├── MovingAverage.hpp
│   ├── Volatility.hpp
│   ├── Regression.hpp
│   └── MonteCarlo.hpp
│
├── src/
│   ├── main.cpp
│   ├── CSVReader.cpp
│   ├── Returns.cpp
│   ├── Statistics.cpp
│   ├── MovingAverage.cpp
│   ├── Volatility.cpp
│   ├── Regression.cpp
│   └── MonteCarlo.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## 7. Planned Extensions

The following capabilities are planned but are not yet part of the completed implementation.

### 7.1 Data and Reporting

- Export calculated indicators and simulation results into CSV files.
- Add automated chart generation and visual analysis.
- Expand input-data validation and edge-case testing.
- Improve reporting and result presentation.

### 7.2 Quantitative Strategy Research

- Develop rule-based trading strategies using implemented indicators.
- Combine multiple indicators into strategy signals.
- Add configurable strategy parameters and risk-management rules.

### 7.3 Historical Backtesting

- Build a historical backtesting engine.
- Simulate strategy decisions against historical market data.
- Track portfolio value, trade history, returns, and drawdowns.
- Account for transaction costs and slippage.

### 7.4 Optimisation and Performance Analysis

- Implement strategy parameter optimisation.
- Compare strategy configurations.
- Analyse performance and risk metrics across different configurations.
- Evaluate model and strategy limitations.

## 8. Model Assumptions and Limitations

The current models are research and simulation tools. Their results depend on historical input data and the assumptions used by each algorithm.

Important limitations include:

- Historical returns and volatility do not guarantee future behaviour.
- The current Monte Carlo implementation assumes constant drift and volatility.
- Monte Carlo shocks are independently sampled from a normal distribution.
- The model does not currently incorporate jumps, changing volatility regimes, or transaction costs.
- Regression describes fitted historical relationships and does not establish predictive accuracy.
- The current analysis is based on a single index dataset.

These limitations will be considered as the engine is extended.

## 9. Building the Project

The project uses CMake and a compatible C++ compiler.

Example configuration and build commands:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable using the appropriate path for your build configuration.

Before execution:

1. Download the historical NIFTY 50 CSV files.
2. Place them in the expected `data/raw/` directory.
3. Check the input paths configured in the application.
4. Build and run the project.

The current implementation uses local data paths, so these may need to be adjusted when running the project on another machine.

## 10. Project Objective

QuantResearchEngine aims to develop a modular C++ framework for quantitative financial research, starting with historical data processing and statistical models and progressing towards strategy development, backtesting, and optimisation.

The emphasis is on implementing the underlying mathematics, understanding model assumptions, evaluating results, and building reliable software components rather than treating quantitative models as black-box calculations.

---

**Repository:** https://github.com/ADITHYA022/QuantResearchEngine

**Dataset Source:** https://www.niftyindices.com/reports/historical-data
