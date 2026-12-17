#include "../include/Station.hpp"

#include <iostream>
#include <iterator>
#include <ranges>

namespace station
{

Station::Station(std::string_view name, std::unique_ptr<IPowerPolicy> policy)
    : m_name{ name }
    , m_policy{ std::move(policy) }
{
    if (!m_policy)
    {
        throw EmptyObjectError{ "политика энергопотребления" };
    }
    std::cout << "[Station] Станция " << m_name << " создана (режим: "
              << m_policy->GetName() << ").\n";
}

Station::~Station() noexcept
{
    // Векторы освободятся сами; элементы уничтожаются по порядку, от первого к последнему
    std::cout << "[Station] Станция " << m_name << " уничтожена.\n";
}

std::string_view Station::GetName() const { return m_name; }

std::string_view Station::GetPolicyName() const { return m_policy->GetName(); }

int Station::GetTotalPower() const
{
    int production = 0;
    int consumption = 0;
    for (const auto& module : m_modules)
    {
        const int balance = module->GetPowerBalance(); // позднее связывание
        if (balance > 0)
        {
            production += balance;
        }
        else
        {
            consumption += -balance;
        }
    }
    // потребление считает объект поведения
    return production - m_policy->AdjustedConsumption(consumption);
}

void Station::SetPolicy(std::unique_ptr<IPowerPolicy> policy)
{
    if (!policy)
    {
        throw EmptyObjectError{ "политика энергопотребления" }; // старая политика не тронута
    }
    m_policy = std::move(policy);
    std::cout << "[Station] Режим энергопотребления: " << m_policy->GetName() << "\n";
}

void Station::AddModule(std::unique_ptr<BaseModule> module)
{
    if (!module)
    {
        throw EmptyObjectError{ "модуль" }; // раньше: сообщение и return
    }
    std::cout << "[Station] Модуль " << module->GetName() << " добавлен на станцию.\n";
    m_modules.push_back(std::move(module)); // вектор сам растёт, ручной учёт вместимости не нужен
}

void Station::AddCrew(const std::shared_ptr<Crew>& crew)
{
    if (!crew)
    {
        throw EmptyObjectError{ "член экипажа" }; // раньше: сообщение и return
    }
    m_crew.push_back(crew); // shared_ptr неявно превращается в weak_ptr
    std::cout << "[Station] " << crew->GetName() << " зачислен в экипаж.\n";
}

void Station::SwitchOffAll()
{
    std::cout << "[Station] Аварийное отключение:\n";
    for (const auto& module : m_modules)
    {
        // Проверка типа: умеет ли модуль отключаться, базовый класс не говорит
        if (auto* device = dynamic_cast<ISwitchable*>(module.get()))
        {
            device->SwitchOff();
        }
        else
        {
            std::cout << "  " << module->GetName()
                      << ": не отключается (нет ISwitchable)\n";
        }
    }
}

void Station::SwitchOnAll()
{
    std::cout << "[Station] Запуск систем:\n";
    for (const auto& module : m_modules)
    {
        if (auto* device = dynamic_cast<ISwitchable*>(module.get()))
        {
            try
            {
                device->SwitchOn();
            }
            catch (const ModuleBrokenError& error)
            {
                // Станция может продолжить работу: сломанный модуль просто пропускаем
                std::cout << "  пропущен (" << error.what() << ")\n";
            }
        }
    }
}

Energy Station::GetProduction() const
{
    Energy total;
    // представление: баланс каждого модуля, только положительные значения; ничего не копируется
    auto produced = m_modules
        | std::views::transform([](const auto& module) { return module->GetPowerBalance(); })
        | std::views::filter([](int balance) { return balance > 0; });
    for (const int balance : produced)
    {
        total += Energy{ balance };
    }
    return total;
}

Energy Station::GetConsumption() const
{
    Energy total;
    auto consumed = m_modules
        | std::views::transform([](const auto& module) { return module->GetPowerBalance(); })
        | std::views::filter([](int balance) { return balance < 0; });
    for (const int balance : consumed)
    {
        total += Energy{ -balance };
    }
    return total;
}

std::optional<std::string> Station::FindModule(std::string_view name) const
{
    const auto found = std::ranges::find_if(
        m_modules, [name](const auto& module) { return module->GetName() == name; });
    if (found != m_modules.end())
    {
        return (*found)->Describe();
    }
    return std::nullopt; // «не найден» — обычный результат, а не ошибка
}

std::optional<std::string> Station::FindModule(int inventoryNumber) const
{
    const auto found = std::ranges::find_if(m_modules, [inventoryNumber](const auto& module) {
        return module->GetInventoryNumber() == inventoryNumber;
    });
    if (found != m_modules.end())
    {
        return (*found)->Describe();
    }
    return std::nullopt;
}

void Station::Report() const
{
    std::cout << "\n=== Станция " << m_name << " (режим: " << m_policy->GetName() << ") ===\n";
    std::cout << "Модулей: " << m_modules.size() << "\n";
    for (const auto& module : m_modules)
    {
        std::cout << " - " << module->Describe() << "\n";
    }
    std::cout << "Экипаж: " << m_crew.size() << "\n";
    for (const auto& member : m_crew)
    {
        if (auto shared = member.lock())
        {
            std::cout << " - " << shared->GetName() << "\n";
        }
        else
        {
            std::cout << " - (член экипажа больше не существует)\n";
        }
    }
    std::cout << "Энергобаланс: " << GetTotalPower() << "\n";
    std::cout << "=====================\n";
}

// ---- ЛР 7: алгоритмы и лямбда-функции ----

void Station::SortByName()
{
    // правило сравнения — лямбда; используется operator< модулей из ЛР 6
    std::ranges::sort(m_modules, [](const auto& left, const auto& right) { return *left < *right; });
}

void Station::SortByStrength()
{
    std::ranges::sort(m_modules, [](const auto& left, const auto& right) {
        return left->GetStrength() > right->GetStrength();
    });
}

std::optional<std::string> Station::WeakestModule() const
{
    // третий аргумент — проекция: какое значение сравнивать
    const auto weakest = std::ranges::min_element(
        m_modules, {}, [](const auto& module) { return module->GetStrength(); });
    if (weakest == m_modules.end())
    {
        return std::nullopt;
    }
    return std::string{ (*weakest)->GetName() };
}

std::optional<std::string> Station::StrongestModule() const
{
    const auto strongest = std::ranges::max_element(
        m_modules, {}, [](const auto& module) { return module->GetStrength(); });
    if (strongest == m_modules.end())
    {
        return std::nullopt;
    }
    return std::string{ (*strongest)->GetName() };
}

std::vector<std::string> Station::ModuleNames() const
{
    std::vector<std::string> names;
    std::ranges::transform(m_modules, std::back_inserter(names), [](const auto& module) {
        return std::string{ module->GetName() };
    });
    return names;
}

std::vector<std::string> Station::ModuleSummaries() const
{
    std::vector<std::string> summaries;
    std::ranges::transform(m_modules, std::back_inserter(summaries), [](const auto& module) {
        return std::string{ module->GetName() } + " (" + std::to_string(module->GetStrength()) + ")";
    });
    return summaries;
}

std::vector<std::string> Station::NamesStartingWith(std::string_view prefix) const
{
    const std::vector<std::string> names = ModuleNames();
    std::vector<std::string> result;
    // unique_ptr копировать нельзя, поэтому копируем названия (строки), а не модули
    std::ranges::copy_if(names, std::back_inserter(result), [prefix](const std::string& name) {
        return name.starts_with(prefix);
    });
    return result;
}

std::vector<std::string> Station::ConsumerNames() const
{
    auto consumers = m_modules
        | std::views::filter([](const auto& module) { return module->GetPowerBalance() < 0; })
        | std::views::transform([](const auto& module) { return std::string{ module->GetName() }; });
    std::vector<std::string> result;
    std::ranges::copy(consumers, std::back_inserter(result)); // представление вычисляется здесь
    return result;
}

std::map<std::string, Energy> Station::ConsumptionByModule() const
{
    std::map<std::string, Energy> result;
    for (const auto& module : m_modules)
    {
        const int balance = module->GetPowerBalance();
        if (balance < 0)
        {
            result[std::string{ module->GetName() }] += Energy{ -balance }; // нет ключа — создаётся Energy{}
        }
    }
    return result;
}

bool Station::HasBrokenModule() const
{
    return std::ranges::any_of(m_modules, [](const auto& module) { return module->IsBroken(); });
}

std::size_t Station::RemoveBroken()
{
    // erase_if удаляет модули и возвращает, сколько удалено; их деструкторы вызываются здесь
    return std::erase_if(m_modules, [](const auto& module) { return module->IsBroken(); });
}

void Station::SetWeakThreshold(int threshold)
{
    m_weakThreshold = threshold;
}

std::size_t Station::CountWeak() const
{
    // [this] даёт лямбде доступ к полю m_weakThreshold; лямбда не живёт дольше станции
    return static_cast<std::size_t>(std::ranges::count_if(m_modules, [this](const auto& module) {
        return module->GetStrength() < m_weakThreshold;
    }));
}

void Station::RequestRepair(std::string_view moduleName)
{
    const std::string name{ moduleName };
    if (std::ranges::find(m_repairQueue, name) == m_repairQueue.end()) // в очереди уже есть?
    {
        m_repairQueue.push_back(name);
    }
}

bool Station::CompleteRepair(std::string_view moduleName)
{
    const std::string name{ moduleName };
    const auto module = std::ranges::find_if(
        m_modules, [&name](const auto& candidate) { return candidate->GetName() == name; });
    if (module == m_modules.end())
    {
        return false; // такого модуля нет: обычный результат
    }
    (*module)->Repair();
    std::erase(m_repairQueue, name); // убрать из очереди, из какого бы места она ни была
    return true;
}

std::list<std::string> Station::GetRepairQueue() const
{
    return m_repairQueue;
}

} // namespace station
