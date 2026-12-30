# QuantResearchEngine

A C++ quantitative research and modelling engine for analysing historical financial market data, calculating statistical and technical indicators, performing regression analysis, and simulating possible future market scenarios.

The project currently uses historical NIFTY 50 index data to implement and evaluate quantitative models. Its longer-term objective is to develop a modular research framework that can support trading strategy development, historical backtesting, and parameter optimisation.

> **Project Status:** Core market-data processing, statistical analysis, moving averages, volatility estimation, regression, and Monte Carlo simulation are implemented. Visualisation, result exports, expanded testing, strategy research, backtesting, and optimisation are planned extensions.

---

## 1. Project Overview

QuantResearchEngine is designed to explore how quantitative models can be implemented using C++. It combines financial mathematics, statistical techniques, numerical computation, and software engineering.

The engine processes historical market observations and calculates indicators that help describe:

- Historical market returns and cumulative performance.
- Risk and volatility characteristics.
- Moving-average trends.
- Historical trend relationships using regression.
- Simulated market scenarios using Monte Carlo methods.

The project focuses on understanding the mathematical foundations of each model and implementing the calculations as reusable C++ modules.

## 2. Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Quantitative model implementation and numerical computation |
| CMake | Project configuration and build management |
| Microsoft Visual C++ (MSVC) | C++ compiler |
| Python and Matplotlib | Planned data visualisation |
| CSV | Historical market data and planned model-result exports |
| Git and GitHub | Version control and project management |

## 3. Dataset

The current implementation uses historical NIFTY 50 index data obtained from NSE Indices.

| Attribute | Details |
|---|---|
| Instrument | NIFTY 50 Index |
| Data frequency | Daily observations |
| Historical period | 27 December 2021 – 24 December 2026 |
| Total observations | 1,240 |
| First recorded close | 17,086.2 |
| Latest recorded close | 25,280.4 |
| Data fields | Date, Open, High, Low, Close |

The data is loaded from CSV files, parsed into structured market-data records, sorted chronologically, and checked for duplicate dates and basic OHLC consistency.

**Note:** Index values represent index points, not the direct price of an individual security.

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

Where:

- $R_t$ = Simple return at time $t$.
- $P_t$ = Current closing price.
- $P_{t-1}$ = Previous closing price.

**Logarithmic Returns**

Calculates continuously compounded returns.

$$
r_t = \ln\left(\frac{P_t}{P_{t-1}}\right)
$$

Where:

- $r_t$ = Logarithmic return.
- $P_t$ = Current closing price.
- $P_{t-1}$ = Previous closing price.

Both return representations are implemented and used in subsequent statistical calculations.

### 4.3 Statistical and Risk Analysis

Implemented calculations include:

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

Where the implementation converts the annual risk-free rate into a daily rate before calculating the annualised Sharpe ratio.

**Maximum Drawdown**

$$
DD_t = \frac{P_t-\text{Peak}_t}{\text{Peak}_t}
$$

The maximum drawdown is the lowest drawdown observed across the historical period.

Annualisation uses an assumption of 252 trading days per year. The Sharpe ratio currently uses a zero annual risk-free rate unless another rate is supplied.

### 4.4 Moving Averages

**Simple Moving Average (SMA)**

Calculates the average closing level over a specified rolling window.

$$
SMA_t = \frac{1}{n}\sum_{i=0}^{n-1}P_{t-i}
$$

**Exponential Moving Average (EMA)**

Applies exponentially decreasing weights to older observations.

$$
EMA_t = \alpha P_t+(1-\alpha)EMA_{t-1}
$$

The smoothing factor is:

$$
\alpha = \frac{2}{n+1}
$$

The current EMA implementation uses the first closing price as its initial value.

### 4.5 EWMA Volatility

Implements exponentially weighted moving variance and volatility estimation.

$$
\sigma_t^2 = \lambda\sigma_{t-1}^2+(1-\lambda)r_t^2
$$

The daily volatility estimate is:

$$
\sigma_t = \sqrt{\sigma_t^2}
$$

The default decay factor is $\lambda=0.94$. The model produces a time series of daily volatility estimates.

### 4.6 Linear Regression

Implements ordinary least-squares linear regression using the relationship between trading-day index and the logarithm of the closing index level.

The regression equation is:

$$
y = a+bx
$$

The slope is calculated using:

$$
b = \frac{\sum_{i=1}^{n}(x_i-\bar{x})(y_i-\bar{y})}
{\sum_{i=1}^{n}(x_i-\bar{x})^2}
$$

The intercept is:

$$
a = \bar{y}-b\bar{x}
$$

The implementation calculates:

- Slope.
- Intercept.
- Coefficient of determination ($R^2$).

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

The implementation uses the C++ random-number library, a Mersenne Twister generator, and normally distributed random shocks.

The current configuration generates 1,000 paths over 252 trading days, using a fixed seed for reproducibility.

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

**Simulation configuration**

| Parameter | Value |
|---|---:|
| Initial index level | 25,280.4 |
| Simulation paths | 1,000 |
| Simulation horizon | 252 trading days |
| Random seed | 42 |

**Simulation outcomes**

| Metric | Result |
|---|---:|
| Mean final index level | 27,789.1 |
| Median final index level | 27,631.8 |
| Minimum final index level | 17,676.8 |
| Maximum final index level | 44,500.4 |
| Paths ending below initial level | 26.9% |

These are simulated outcomes generated under the model's assumptions. They are not guaranteed future prices, market forecasts, or measured real-world probabilities.

## 6. Project Architecture

The project uses separate headers and source files to keep the individual components modular.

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

The following capabilities are not yet part of the completed implementation.

### 7.1 Data and Reporting

- Export calculated indicators and simulation results into CSV files.
- Add automated chart generation and visual analysis.
- Expand input-data validation and edge-case testing.
- Improve reporting and result presentation.

### 7.2 Quantitative Strategy Research

- Develop rule-based trading strategies using the implemented indicators.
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

The current models are research and simulation tools. Their results depend on the quality of historical input data and the assumptions used by each algorithm.

Important limitations include:

- Historical returns and volatility do not guarantee future behaviour.
- The current Monte Carlo implementation assumes constant drift and volatility.
- Monte Carlo shocks are independently sampled from a normal distribution.
- The model does not currently incorporate jumps, changing volatility regimes, or transaction costs.
- Regression describes fitted historical relationships and does not establish predictive accuracy.
- The current analysis is based on a single index dataset.

These limitations will be considered as the engine is extended.

## 9. Building the Project

The project uses CMake and a C++ compiler.

Example configuration and build commands:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable using the appropriate path for your build configuration.

The historical CSV files should be placed in the expected data directory. The current implementation uses local data paths, so these may need to be adjusted when running the project on another machine.

## 10. Project Objective

QuantResearchEngine aims to develop a modular C++ framework for quantitative financial research, starting with historical data processing and statistical models and progressing towards strategy development, backtesting, and optimisation.

The emphasis is on implementing the underlying mathematics, understanding model assumptions, evaluating results, and building reliable software components rather than treating quantitative models as black-box calculations.

---

**Repository:** https://github.com/ADITHYA022/QuantResearchEngine
