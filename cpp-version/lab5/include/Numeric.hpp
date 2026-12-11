#pragma once

#include <concepts>
#include <stdexcept>

namespace station
{

// Концепт: тип - целое число или число с плавающей точкой.
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Какую долю (в процентах) part составляет от whole.
template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }

    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

} // namespace station