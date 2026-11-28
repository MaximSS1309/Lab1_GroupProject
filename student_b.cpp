#include "shared_types.h"

#include <chrono>
#include <cmath>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

std::unique_ptr<Result> calculateB(std::shared_ptr<const InputData> data)
{
    if (!data || data->matrix.empty())
    {
        throw std::invalid_argument("Matrix must not be empty");
    }
    data->validate();

    auto start = std::chrono::steady_clock::now();

    const std::size_t n = data->size();
    Matrix a = data->matrix;
    long long ops = 0;
    double sign = 1.0;
    constexpr double eps = 1e-12;

    for (std::size_t col = 0; col < n; ++col)
    {
        std::size_t pivot = col;
        for (std::size_t row = col + 1; row < n; ++row)
        {
            ++ops;
            if (std::fabs(a[row][col]) > std::fabs(a[pivot][col]))
            {
                pivot = row;
            }
        }

        if (std::fabs(a[pivot][col]) <= eps)
        {
            auto end = std::chrono::steady_clock::now();
            double us = std::chrono::duration<double, std::micro>(end - start).count();
            return std::make_unique<Result>(Result{0.0, ops, us});
        }

        if (pivot != col)
        {
            std::swap(a[col], a[pivot]);
            sign = -sign;
            ops += static_cast<long long>(n);
        }

        for (std::size_t row = col + 1; row < n; ++row)
        {
            double factor = a[row][col] / a[col][col];
            ++ops;
            for (std::size_t k = col + 1; k < n; ++k)
            {
                a[row][k] -= factor * a[col][k];
                ops += 2;
            }
        }
    }

    double det = sign;
    for (std::size_t i = 0; i < n; ++i)
    {
        det *= a[i][i];
        ++ops;
    }

    auto end = std::chrono::steady_clock::now();
    double us = std::chrono::duration<double, std::micro>(end - start).count();

    return std::make_unique<Result>(Result{det, ops, us});
}