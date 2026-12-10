#pragma once

#include <compare>
#include <ostream>

namespace station
{

// Значимый класс: количество единиц энергии.
// Складывается, умножается на число и сравнивается как обычное число.
class Energy
{
private:
    int m_units{ 0 };

public:
    Energy() = default;
    explicit Energy(int units)
        : m_units{ units }
    {}

    [[nodiscard]] int GetUnits() const { return m_units; }

    // Составные операторы - методы: меняют сам объект и возвращают ссылку на него.
    Energy& operator+=(Energy other)
    {
        m_units += other.m_units;
        return *this;
    }

    Energy& operator*=(int factor)
    {
        m_units *= factor;
        return *this;
    }

    // Обычные бинарные операторы - свободные функции.
    friend Energy operator+(Energy left, Energy right)
    {
        left += right;
        return left;
    }

    friend Energy operator*(Energy value, int factor)
    {
        value *= factor;
        return value;
    }

    // Чтобы работало и 3 * energy.
    friend Energy operator*(int factor, Energy value)
    {
        return value * factor;
    }

    // Все шесть сравнений: ==, !=, <, <=, >, >=.
    auto operator<=>(const Energy&) const = default;

    // Вывод значения энергии в поток.
    friend std::ostream& operator<<(std::ostream& out, Energy energy)
    {
        return out << energy.m_units << " ед.";
    }
};

} // namespace station