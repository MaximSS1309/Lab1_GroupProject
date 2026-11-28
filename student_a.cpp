// Студент А: обчислення визначника розкладом за першим рядком (метод Лапласа).
#include "shared_types.h"

#include <chrono>

namespace
{
    Matrix minorOf(const Matrix& m, std::size_t skipCol)
    {
        const std::size_t n = m.size();
        Matrix minor;
        minor.reserve(n - 1);
        for (std::size_t r = 1; r < n; ++r)
        {
            std::vector<double> row;
            row.reserve(n - 1);
            for (std::size_t c = 0; c < n; ++c)
                if (c != skipCol)
                    row.push_back(m[r][c]);
            minor.push_back(std::move(row));
        }
        return minor;
    }

    double laplace(const Matrix& m, long long& ops)
    {
        const std::size_t n = m.size();
        if (n == 0) return 1.0;
        if (n == 1) return m[0][0];
        if (n == 2)
        {
            ops += 3; // 2 множення + 1 віднімання
            return m[0][0] * m[1][1] - m[0][1] * m[1][0];
        }

        double det = 0.0;
        for (std::size_t col = 0; col < n; ++col)
        {
            const double sign = (col % 2 == 0) ? 1.0 : -1.0;
            det += sign * m[0][col] * laplace(minorOf(m, col), ops);
            ops += 3; // 2 множення + 1 додавання
        }
        return det;
    }
}

std::unique_ptr<Result> calculateA(std::shared_ptr<const InputData> data)
{
    data->validate();

    const auto start = std::chrono::steady_clock::now();
    long long ops = 0;
    const double det = laplace(data->matrix, ops);
    const auto end = std::chrono::steady_clock::now();

    const double us = std::chrono::duration<double, std::micro>(end - start).count();
    return std::make_unique<Result>(Result{det, ops, us});
}