#pragma once

#include "Energy.hpp"

#include <functional>
#include <utility>

namespace station
{

// Рассчитывает затраты энергии на ремонт. Правило расчёта хранится в поле std::function
// и задаётся лямбдой; его можно заменить во время работы.
class RepairPlanner
{
private:
    std::function<Energy(int)> m_policy{}; // принимает величину повреждения, возвращает затраты

public:
    explicit RepairPlanner(std::function<Energy(int)> policy)
        : m_policy{ std::move(policy) }
    {}

    void SetPolicy(std::function<Energy(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] Energy CostFor(int damage) const
    {
        return m_policy(damage); // пустой std::function бросил бы std::bad_function_call
    }
};

} // namespace station
