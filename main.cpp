#include <iostream>
#include <memory>
#include "shared_types.h"

int main()
{
    auto data = std::make_shared<const InputData>(InputData{
        {{2, -1, 0},
         {1, 3, 4},
         {0, 5, -2}}});

    // ===== ВИКЛИК АЛГОРИТМІВ =====
    auto resultA = calculateA(data);
    auto [detA, opsA, timeA] = *resultA;
    std::cout << "A (Лаплас): det = " << detA << ", операцій = " << opsA
              << ", час = " << timeA << " мкс\n";
    // =============================

    return 0;
}