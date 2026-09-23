#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <vector>

// Варіант 5. Обчислення визначника квадратної матриці.

using Matrix = std::vector<std::vector<double>>;

// Спільні вхідні дані: квадратна матриця A розмірності n x n.
struct InputData
{
    Matrix matrix;

    std::size_t size() const { return matrix.size(); }

    void validate() const
    {
        for (const auto& row : matrix)
            if (row.size() != matrix.size())
                throw std::invalid_argument("Matrix must be square");
    }
};

// Результат роботи алгоритму (усі поля публічні -> працюють structured bindings).
struct Result
{
    double determinant;     // значення визначника
    long long operations;   // кількість арифметичних операцій (+, -, *, /)
    double time_us;         // час виконання, мкс
};

// Студент А: розклад за елементами рядка (метод Лапласа), рекурсія по мінорах.
std::unique_ptr<Result> calculateA(std::shared_ptr<const InputData> data);

// Студент Б: приведення до трикутного вигляду (метод Гаусса) з перестановками рядків.
std::unique_ptr<Result> calculateB(std::shared_ptr<const InputData> data);
