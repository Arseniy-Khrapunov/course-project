#pragma once

#include "BaseModule.hpp"
#include "Crew.hpp"
#include "Energy.hpp"
#include "IPowerPolicy.hpp"
#include "ISwitchable.hpp"
#include "StationExceptions.hpp"

#include <algorithm>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace station
{

class Station
{
private:
    std::string m_name;

    // Композиция: станция единолично владеет модулями любых видов.
    // vector хранит указатели на базовый класс: в нём лежат и жилые модули, и лаборатории, и реакторы
    std::vector<std::unique_ptr<BaseModule>> m_modules;

    // Агрегация: станция только наблюдает за экипажем
    std::vector<std::weak_ptr<Crew>> m_crew;

    // Объект поведения: как считать потребление энергии (конфигурирование)
    std::unique_ptr<IPowerPolicy> m_policy;

    // Очередь на ремонт: часто выходят из середины, поэтому list
    std::list<std::string> m_repairQueue;
    int m_weakThreshold{ 30 }; // прочность ниже порога считается «слабой»

public:
    // Статическое конфигурирование: политика задаётся при создании.
    // Бросает EmptyObjectError, если политика пуста.
    Station(std::string_view name, std::unique_ptr<IPowerPolicy> policy);
    ~Station() noexcept;
    Station(const Station&) = delete;
    Station& operator=(const Station&) = delete;
    Station(Station&&) noexcept = default;
    Station& operator=(Station&&) noexcept = default;

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] int GetTotalPower() const;
    [[nodiscard]] std::string_view GetPolicyName() const;
    [[nodiscard]] Energy GetProduction() const;
    [[nodiscard]] Energy GetConsumption() const;

    // Динамическое конфигурирование: политику можно заменить во время работы.
    // Бросает EmptyObjectError; при исключении прежняя политика остаётся.
    void SetPolicy(std::unique_ptr<IPowerPolicy> policy);

    // Оба бросают EmptyObjectError при пустом аргументе
    void AddModule(std::unique_ptr<BaseModule> module);
    void AddCrew(const std::shared_ptr<Crew>& crew);

    // Проверка типа во время выполнения: отключается только то, что реализует ISwitchable
    void SwitchOffAll();
    void SwitchOnAll(); // сломанные модули пропускает, перехватывая ModuleBrokenError
    // Перегрузка: версия выбирается по типу аргумента.
    [[nodiscard]] std::optional<std::string> FindModule(std::string_view name) const;
    [[nodiscard]] std::optional<std::string> FindModule(int inventoryNumber) const;

    // ---- ЛР 7: алгоритмы и лямбда-функции ----
    void SortByName();     // std::ranges::sort, правило сравнения — лямбда
    void SortByStrength(); // от самого прочного к самому слабому

    [[nodiscard]] std::optional<std::string> WeakestModule() const;   // min_element
    [[nodiscard]] std::optional<std::string> StrongestModule() const; // max_element
    [[nodiscard]] std::vector<std::string> ModuleNames() const;       // transform
    [[nodiscard]] std::vector<std::string> ModuleSummaries() const;   // transform
    [[nodiscard]] std::vector<std::string> NamesStartingWith(std::string_view prefix) const; // copy_if
    [[nodiscard]] std::vector<std::string> ConsumerNames() const;     // views::filter | views::transform
    [[nodiscard]] std::map<std::string, Energy> ConsumptionByModule() const; // map: по названию
    [[nodiscard]] bool HasBrokenModule() const;                       // any_of
    std::size_t RemoveBroken();                                       // erase_if

    // Условие приходит лямбдой из вызывающего кода
    template <typename Predicate>
    [[nodiscard]] std::size_t CountIf(Predicate predicate) const
    {
        return static_cast<std::size_t>(std::ranges::count_if(
            m_modules, [&predicate](const auto& module) { return predicate(*module); }));
    }

    void SetWeakThreshold(int threshold);
    [[nodiscard]] std::size_t CountWeak() const; // лямбда с захватом [this]

    void RequestRepair(std::string_view moduleName);
    bool CompleteRepair(std::string_view moduleName);
    [[nodiscard]] std::list<std::string> GetRepairQueue() const;

    void Report() const;
};

} // namespace station
