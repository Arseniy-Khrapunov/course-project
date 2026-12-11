#pragma once

#include "ISwitchable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace station
{

// Панель управления однотипными устройствами.
// Тип T обязан реализовывать ISwitchable: это проверяется при компиляции.
template <typename T>
requires std::derived_from<T, ISwitchable>
class SwitchPanel
{
private:
    std::vector<std::unique_ptr<T>> m_items{};

public:
    // Обычные методы: всё нужное задано параметром класса T.
    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    // Возвращает T&, поэтому доступны методы конкретного типа.
    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    [[nodiscard]] std::size_t CountOn() const
    {
        std::size_t count = 0;
        for (const auto& item : m_items)
        {
            if (item->IsOn())
            {
                ++count;
            }
        }
        return count;
    }

    void SwitchAllOff()
    {
        for (auto& item : m_items)
        {
            item->SwitchOff();
        }
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // Шаблонный метод: свой параметр U, помимо T.
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAll(SwitchPanel<U>& other)
    {
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }
};

} // namespace station