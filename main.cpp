#include "shared_types.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>

namespace
{
    Matrix randomMatrix(std::size_t n, unsigned seed)
    {
        std::mt19937 gen(seed);
        std::uniform_real_distribution<double> dist(-5.0, 5.0);
        Matrix m(n, std::vector<double>(n));
        for (auto& row : m)
            for (auto& x : row)
                x = dist(gen);
        return m;
    }

    bool almostEqual(double a, double b)
    {
        return std::fabs(a - b) <= 1e-9 * std::max({1.0, std::fabs(a), std::fabs(b)});
    }

    void compare(const std::shared_ptr<const InputData>& data)
    {
        // Один і той самий екземпляр вхідних даних передається обом алгоритмам.
        auto resultA = calculateA(data);
        auto resultB = calculateB(data);

        auto [detA, opsA, timeA] = *resultA;
        auto [detB, opsB, timeB] = *resultB;

        std::cout << std::setw(4) << data->size()
                  << std::setw(16) << std::setprecision(6) << detA
                  << std::setw(16) << detB
                  << std::setw(14) << opsA
                  << std::setw(10) << opsB
                  << std::setw(14) << std::fixed << std::setprecision(1) << timeA
                  << std::setw(12) << timeB
                  << std::defaultfloat
                  << (almostEqual(detA, detB) ? "   OK" : "   MISMATCH")
                  << '\n';
    }
}

int main()
{
    // Контрольний приклад: det = -54
    auto sample = std::make_shared<const InputData>(InputData{
        {{2, -1, 0},
         {1, 3, 4},
         {0, 5, -2}}});
    std::cout << "Контрольна матриця 3x3 (очікуваний визначник: -54)\n";
    {
        auto [d, ops, t] = *calculateA(sample);
        std::cout << "  A (Лаплас): det = " << d << ", операцій = " << ops << ", час = " << t << " мкс\n";
    }
    {
        auto [d, ops, t] = *calculateB(sample);
        std::cout << "  B (Гаусс):  det = " << d << ", операцій = " << ops << ", час = " << t << " мкс\n\n";
    }

    // Порівняння на матрицях різної розмірності
    std::cout << std::setw(4) << "n"
              << std::setw(16) << "det A"
              << std::setw(16) << "det B"
              << std::setw(14) << "ops A"
              << std::setw(10) << "ops B"
              << std::setw(14) << "time A, us"
              << std::setw(12) << "time B, us" << '\n';

    for (std::size_t n : {2, 3, 5, 7, 8, 9, 10})
    {
        auto data = std::make_shared<const InputData>(InputData{randomMatrix(n, 42u + static_cast<unsigned>(n))});
        compare(data);
    }
    return 0;
}
