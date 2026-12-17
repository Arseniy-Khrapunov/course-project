#pragma once

#include "Energy.hpp"

#include <string>
#include <variant>

namespace station
{

// Ремонт силами экипажа: кто чинит и сколько энергии затрачено
struct ByCrew
{
    std::string engineer{};
    Energy cost{};
};

// Ремонт дроном: номер дрона и затраты энергии
struct ByDrone
{
    int droneId{ 0 };
    Energy cost{};
};

// Замена модуля запасным: затрат энергии на ремонт нет
struct Replacement
{
    std::string spareName{};
};

// Способ ремонта: ровно один из трёх вариантов, у каждого свои данные
using RepairMethod = std::variant<ByCrew, ByDrone, Replacement>;

} // namespace station
