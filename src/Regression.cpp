#include "Regression.hpp"
#include <cmath>

RegressionResult calculateLinearRegression(
    const std::vector<double>& x,
    const std::vector<double>& y
)
{
    RegressionResult result{};

    if (x.size() != y.size() || x.size() < 2)
        return result;
    double meanX = 0.0;
    double meanY = 0.0;

    for (std::size_t i = 0; i < x.size(); ++i)
    {
        meanX += x[i];
        meanY += y[i];
    }

    meanX /= x.size();
    meanY /= y.size();

    double numerator = 0.0;
    double denominator = 0.0;

    for (std::size_t i = 0; i < x.size(); ++i)
    {
        double diffX = x[i] - meanX;
        double diffY = y[i] - meanY;

        numerator += diffX * diffY;
        denominator += diffX * diffX;
    }

    if (denominator == 0.0)
        return result;

    result.slope = numerator / denominator;

    result.intercept = meanY - result.slope * meanX;

    double ssResidual = 0.0;
    double ssTotal = 0.0;

    for (std::size_t i = 0; i < y.size(); ++i)
    {
        double predictedY =
            result.intercept + result.slope * x[i];

        double residual = y[i] - predictedY;
        double totalDifference = y[i] - meanY;

        ssResidual += residual * residual;
        ssTotal += totalDifference * totalDifference;
    }

    if (ssTotal == 0.0)
        result.rSquared = 1.0;
    else
        result.rSquared = 1.0 - (ssResidual / ssTotal);

    return result;

}

std::vector<RegressionResult> calculateRollingRegression(
    const std::vector<double>& x,
    const std::vector<double>& y,
    std::size_t window
)
{
    std::vector<RegressionResult> results;

    if (x.size() != y.size() ||
        window < 2 ||
        window > x.size())
    {
        return results;
    }

    for (std::size_t i = 0; i <= x.size() - window; ++i)
    {
        std::vector<double> windowX(
            x.begin() + i,
            x.begin() + i + window
        );

        std::vector<double> windowY(
            y.begin() + i,
            y.begin() + i + window
        );

        RegressionResult result =
            calculateLinearRegression(windowX, windowY);

        results.push_back(result);
    }

    return results;
}