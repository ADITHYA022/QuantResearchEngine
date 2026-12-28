#pragma once

#include <vector>

struct RegressionResult
{
    double slope;
    double intercept;
    double rSquared;
};

RegressionResult calculateLinearRegression(
    const std::vector<double>& x,
    const std::vector<double>& y
);

std::vector<RegressionResult> calculateRollingRegression(
    const std::vector<double>& x,
    const std::vector<double>& y,
    std::size_t window
);