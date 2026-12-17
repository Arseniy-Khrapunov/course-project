#include "../include/BoostPower.hpp"
#include "../include/Crew.hpp"
#include "../include/EconomyPower.hpp"
#include "../include/ISwitchable.hpp"
#include "../include/LabModule.hpp"
#include "../include/LivingModule.hpp"
#include "../include/Overloaded.hpp"
#include "../include/ReactorModule.hpp"
#include "../include/RepairMethod.hpp"
#include "../include/RepairPlanner.hpp"
#include "../include/StandardPower.hpp"
#include "../include/Station.hpp"
#include "../include/StationExceptions.hpp"
#include "../include/Energy.hpp"
#include "../include/Numeric.hpp"
#include "../include/SwitchPanel.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <span>
#include <typeinfo>
#include <variant>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace station;

namespace
{

// Работает через интерфейс и не знает, какой именно класс перед ней
void EmergencyShutdown(ISwitchable& device)
{
    if (device.IsOn())
    {
        device.SwitchOff();
    }
}

// Проверка типа: отключить можно только то, что реализует ISwitchable
void TrySwitchOff(BaseModule& module)
{
    if (auto* device = dynamic_cast<ISwitchable*>(&module))
    {
        device->SwitchOff();
    }
    else
    {
        std::cout << "  " << module.GetName() << ": отключить нельзя — не реализует ISwitchable\n";
    }
}

// Исключение перехватывается там, где понятно, что делать: починить и повторить
void SwitchOnWithRepair(BaseModule& module)
{
    auto* device = dynamic_cast<ISwitchable*>(&module);
    if (device == nullptr)
    {
        return;
    }
    try
    {
        device->SwitchOn();
    }
    catch (const ModuleBrokenError& error)
    {
        std::cout << "  Ошибка: " << error.what() << " — ремонтируем и повторяем\n";
        module.Repair();
        device->SwitchOn();
    }
}

} // namespace

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << std::boolalpha;
    std::cout << "===== ЛР 5. Полиморфизм =====\n";

    LabModule lab{ "Лаборатория", 90, std::make_shared<Dock>("B-2"), "биология" };
    ReactorModule reactor{ "Реактор-1", 100, std::make_shared<Dock>("R-1"), 120 };
    LivingModule living{ "Жилой отсек", 100, std::make_shared<Dock>("A-1"), 4 };

    // 1. Интерфейс: функция работает через ISwitchable
    std::cout << "\n--- 1. Интерфейс ISwitchable ---\n";
    EmergencyShutdown(lab);
    EmergencyShutdown(reactor);
    std::cout << "lab.IsOn(): " << lab.IsOn() << ", reactor.IsOn(): " << reactor.IsOn() << "\n";

    // 2. Множественное наследование: один объект виден и как BaseModule, и как ISwitchable
    std::cout << "\n--- 2. Множественное наследование ---\n";
    BaseModule& asModule = lab;
    ISwitchable& asDevice = lab;
    std::cout << "Как BaseModule: " << asModule.GetName() << " [" << asModule.GetSerial() << "]\n";
    std::cout << "Как ISwitchable: включена = " << asDevice.IsOn() << "\n";

    // 3. Раннее и позднее связывание
    std::cout << "\n--- 3. Раннее и позднее связывание ---\n";
    lab.SwitchOn();
    std::cout << "lab.GetKind() (тип LabModule):       " << lab.GetKind() << "\n";
    std::cout << "asModule.GetKind() (BaseModule&):    " << asModule.GetKind()
              << "   <- раннее: по типу ссылки\n";
    std::cout << "asModule.Describe() (BaseModule&):\n  " << asModule.Describe()
              << "\n   ^ позднее: по настоящему типу объекта\n";
    const BaseModule& livingRef = living;
    std::cout << "living.GetKind(): " << living.GetKind()
              << ", livingRef.GetKind(): " << livingRef.GetKind() << "\n";

    // 4. Проверка типа во время выполнения
    std::cout << "\n--- 4. dynamic_cast ---\n";
    TrySwitchOff(living);
    TrySwitchOff(lab);
    try
    {
        ISwitchable& device = dynamic_cast<ISwitchable&>(living); // ссылка: исключение
        device.SwitchOff();
    }
    catch (const std::bad_cast& error)
    {
        std::cout << "  dynamic_cast к ссылке бросил исключение: " << error.what() << "\n";
    }

    // 5. Конфигурирование: объект поведения IPowerPolicy
    std::cout << "\n--- 5. Конфигурирование станции ---\n";
    Station station{ "МКС-1", std::make_unique<StandardPower>() }; // статически
    station.AddModule(std::make_unique<ReactorModule>("Реактор-2", 100,
                                                      std::make_shared<Dock>("R-2"), 120));
    auto spare = std::make_unique<ReactorModule>("Резервный реактор", 100,
                                                 std::make_shared<Dock>("R-3"), 80);
    spare->Damage(100); // сломан
    station.AddModule(std::move(spare));
    station.AddModule(std::make_unique<LivingModule>("Жилой отсек-2", 100,
                                                     std::make_shared<Dock>("A-2"), 4));
    station.AddModule(std::make_unique<LabModule>("Лаборатория-2", 95,
                                                  std::make_shared<Dock>("B-3"), "химия"));
    station.Report();
    station.SetPolicy(std::make_unique<EconomyPower>()); // динамически
    std::cout << "Энергобаланс: " << station.GetTotalPower() << "\n";
    station.SetPolicy(std::make_unique<BoostPower>());
    std::cout << "Энергобаланс: " << station.GetTotalPower() << "\n";
    station.SetPolicy(std::make_unique<StandardPower>());
    station.SwitchOffAll();
    std::cout << "Энергобаланс после отключения: " << station.GetTotalPower() << "\n";
    station.SwitchOnAll();
    std::cout << "Энергобаланс после запуска: " << station.GetTotalPower() << "\n";

    // 6. Исключения
    std::cout << "\n--- 6. Исключения ---\n";
    std::cout << "[6.1 нарушение правила при создании; свёртка стека]\n";
    try
    {
        LivingModule temp{ "Временный", 50, std::make_shared<Dock>("T-1"), 2 };
        LabModule broken{ "Брак", -10, std::make_shared<Dock>("T-2"), "химия" };
        std::cout << "  сюда управление не дойдёт\n";
    }
    catch (const InvalidStrengthError& error)
    {
        std::cout << "  Перехвачено нарушение правила: " << error.what() << "\n";
        std::cout << "  Выдано номеров: " << BaseModule::GetCreatedCount()
                  << " (номер неудавшегося модуля не потрачен)\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  Другая ошибка: " << error.what() << "\n";
    }

    std::cout << "[6.2 отрицательный урон; порядок catch: частный -> общий]\n";
    try
    {
        living.Damage(20);
        std::cout << "  урон 20 нанесён, прочность " << living.GetStrength() << "\n";
        living.Damage(-5);
    }
    catch (const InvalidDamageError& error)
    {
        std::cout << "  Перехвачено нарушение правила: " << error.what() << "\n";
    }
    catch (const std::logic_error& error)
    {
        std::cout << "  Логическая ошибка: " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  Ошибка: " << error.what() << "\n";
    }

    std::cout << "[6.3 сломанный реактор: перехват, ремонт и повтор]\n";
    reactor.Damage(100);
    SwitchOnWithRepair(reactor);

    std::cout << "[6.4 пустой модуль]\n";
    try
    {
        station.AddModule(nullptr);
    }
    catch (const EmptyObjectError& error)
    {
        std::cout << "  Перехвачено нарушение правила: " << error.what() << "\n";
    }

    std::cout << "[6.5 погибший член экипажа]\n";
    auto engineer = std::make_shared<Crew>("Иванов", Crew::Role::eEngineer);
    station.AddCrew(engineer);
    try
    {
        engineer->Wound();
        engineer->Heal();
        engineer->Kill();
        engineer->Heal();
    }
    catch (const DeadCrewError& error)
    {
        std::cout << "  Перехвачено нарушение правила: " << error.what() << "\n";
    }
	
	std::cout << "\n===== ЛР 6. Статический полиморфизм =====\n";

	// 7. Перегрузка функций: версия выбирается по типу аргумента при компиляции
	std::cout << "\n--- 7. Перегрузка FindModule ---\n";

	const auto byName = station.FindModule("Лаборатория-2");
	std::cout << "по названию: " << byName.value_or("не найден") << "\n";

	constexpr int LAB_NUMBER{ 7 };
	const auto byNumber = station.FindModule(LAB_NUMBER);
	std::cout << "по номеру " << LAB_NUMBER << ": "
			  << byNumber.value_or("не найден") << "\n";

	const auto missing = station.FindModule("Несуществующий");
	std::cout << "по названию: " << missing.value_or("не найден") << "\n";

	// 8. Перегрузка операторов
	std::cout << "\n--- 8. Перегрузка операторов ---\n";

	const Energy output{ 120 };
	const Energy lamp{ 15 };

	Energy load = lamp * 3 + Energy{ 5 };

	std::cout << "lamp * 3 + 5    = " << load << "\n";

	load += output;
	std::cout << "load += 120     = " << load << "\n";

	load *= 2;
	std::cout << "load *= 2       = " << load
			  << ", 2 * lamp = " << 2 * lamp << "\n";

	std::cout << "lamp < output: " << (lamp < output)
			  << ", lamp == Energy{ 15 }: " << (lamp == Energy{ 15 })
			  << ", output >= load: " << (output >= load) << "\n";

	{
		LabModule twin{
			"Лаборатория", 70, std::make_shared<Dock>("L-9"), "химия"
		};

		std::cout << "lab == twin (то же название и вид): "
				  << (lab == twin) << "\n";

		std::cout << "lab != reactor: " << (lab != reactor)
				  << ", lab < reactor: " << (lab < reactor)
				  << ", living < lab: " << (living < lab) << "\n";
	}

	// 9. Оператор вывода <<
	std::cout << "\n--- 9. Оператор вывода << ---\n";

	std::cout << "Energy (friend): " << output << "\n";

	const BaseModule& asBase = reactor;
	std::cout << "BaseModule& -> " << asBase << "\n";

	const BaseModule& asBaseLiving = living;
	std::cout << "BaseModule& -> " << asBaseLiving << "\n";

	// 10. Шаблонная функция с концептом
	std::cout << "\n--- 10. Шаблонная функция Percent ---\n";

	const Energy production = station.GetProduction();
	const Energy consumption = station.GetConsumption();

	std::cout << "Производство: " << production
			  << ", потребление: " << consumption << "\n";

	std::cout << "Нагрузка станции: "
			  << Percent(consumption.GetUnits(), production.GetUnits())
			  << " %\n";

	std::cout << "Доля 1.5 из 6.0: "
			  << Percent(1.5, 6.0) << " %\n";

	try
	{
		std::cout << Percent(5, 0) << "\n";
	}
	catch (const std::invalid_argument& error)
	{
		std::cout << " Перехвачено: " << error.what() << "\n";
	}

	// Percent(std::string{ "3" }, std::string{ "12" });
	// не скомпилируется: string не Numeric

	// Percent(3, 12.0);
	// не скомпилируется: T = int и double

	// 11. Шаблонный класс SwitchPanel<T>
	std::cout << "\n--- 11. Шаблонный класс SwitchPanel ---\n";

	SwitchPanel<LabModule> labs;

	labs.Add(std::make_unique<LabModule>(
		"Лаборатория-А", 90, std::make_shared<Dock>("P-1"), "физика"
	));

	labs.Add(std::make_unique<LabModule>(
		"Лаборатория-Б", 85, std::make_shared<Dock>("P-2"), "химия"
	));

	labs[1].WriteLog("опыт №1");
	labs[1].SwitchOff();

	std::cout << "labs: включено " << labs.CountOn()
			  << " из " << labs.Size() << "\n";

	SwitchPanel<ReactorModule> reactors;

	reactors.Add(std::make_unique<ReactorModule>(
		"Реактор-А", 100, std::make_shared<Dock>("P-3"), 90
	));

	SwitchPanel<ISwitchable> everything;

	everything.TakeAll(labs);
	everything.TakeAll(reactors);

	std::cout << "everything: " << everything.Size()
			  << ", labs: " << labs.Size()
			  << ", reactors: " << reactors.Size() << "\n";

	everything.SwitchAllOff();

	std::cout << "everything: включено " << everything.CountOn()
			  << " из " << everything.Size() << "\n";

	// SwitchPanel<LivingModule> bad;
	// не скомпилируется: LivingModule не реализует ISwitchable

	// labs.TakeAll(everything);
	// не скомпилируется: ISwitchable не наследник LabModule

    std::cout << "\n===== ЛР 7. Контейнеры, алгоритмы и лямбда-функции =====\n";

    // Обобщённая лямбда: одна запись печатает любой контейнер (используется ниже, см. блок 19)
    auto printAll = [](const auto& container)
    {
        for (const auto& element : container)
        {
            std::cout << element << "; ";
        }
        std::cout << "\n";
    };

    // 12. vector<unique_ptr<BaseModule>>: модули разных видов лежат в одном контейнере
    std::cout << "\n--- 12. Контейнер vector и сортировка ---\n";
    Station orbit{ "Орбита-2", std::make_unique<StandardPower>() };
    std::vector<std::unique_ptr<BaseModule>> batch;
    batch.push_back(std::make_unique<LivingModule>("Жилой отсек-А", 95, std::make_shared<Dock>("1"), 3));
    batch.push_back(std::make_unique<LabModule>("Лаборатория-Б", 40, std::make_shared<Dock>("2"), "химия"));
    batch.push_back(std::make_unique<ReactorModule>("Реактор-В", 100, std::make_shared<Dock>("3"), 100));
    batch.push_back(std::make_unique<LabModule>("Лаборатория-А", 85, std::make_shared<Dock>("4"), "физика"));
    batch.push_back(std::make_unique<LivingModule>("Жилой отсек-Б", 25, std::make_shared<Dock>("5"), 2));
    batch.push_back(std::make_unique<ReactorModule>("Реактор-Г", 100, std::make_shared<Dock>("6"), 60));
    batch.back()->Damage(100); // последний реактор сломан
    for (auto& module : batch)
    {
        orbit.AddModule(std::move(module));
    }
    batch.clear();
    std::cout << "порядок добавления: ";
    printAll(orbit.ModuleSummaries());
    orbit.SortByName();
    std::cout << "по названию:        ";
    printAll(orbit.ModuleSummaries());
    orbit.SortByStrength();
    std::cout << "по прочности:       ";
    printAll(orbit.ModuleSummaries());

    // 13. Поиск
    std::cout << "\n--- 13. Поиск: find_if, min_element, max_element ---\n";
    std::cout << "find_if (по названию): " << orbit.FindModule("Лаборатория-А").value_or("не найден") << "\n";
    std::cout << "find_if (нет такого):  " << orbit.FindModule("Склад").value_or("не найден") << "\n";
    std::cout << "самый слабый (min_element): " << orbit.WeakestModule().value_or("нет модулей") << "\n";
    std::cout << "самый прочный (max_element): " << orbit.StrongestModule().value_or("нет модулей") << "\n";

    // 14. Подборки, преобразование и проверка
    std::cout << "\n--- 14. transform, copy, copy_if, any_of, views, remove ---\n";
    auto names = orbit.ModuleNames(); // transform
    std::cout << "названия (transform):       ";
    printAll(names);
    std::vector<std::string> archive;
    std::ranges::copy(names, std::back_inserter(archive)); // copy
    std::cout << "копия (copy):               ";
    printAll(archive);
    std::cout << "лаборатории (copy_if):      ";
    printAll(orbit.NamesStartingWith("Лаборатория"));
    std::cout << "есть сломанные (any_of):    " << orbit.HasBrokenModule() << "\n";
    std::cout << "потребители (views):        ";
    printAll(orbit.ConsumerNames());
    archive.erase(std::remove(archive.begin(), archive.end(), std::string{ "Реактор-Г" }), archive.end());
    std::cout << "после remove + erase:       ";
    printAll(archive);

    // 15. Захват переменных
    std::cout << "\n--- 15. Захват по значению, по ссылке и [this] ---\n";
    int limit = 50;
    auto byValue = [limit](const BaseModule& module) { return module.GetStrength() < limit; };
    auto byReference = [&limit](const BaseModule& module) { return module.GetStrength() < limit; };
    limit = 90; // меняем переменную ПОСЛЕ создания обеих лямбд
    std::cout << "по значению (копия limit = 50): " << orbit.CountIf(byValue) << " модулей слабее\n";
    std::cout << "по ссылке (видит limit = 90):   " << orbit.CountIf(byReference) << " модулей слабее\n";
    orbit.SetWeakThreshold(30);
    std::cout << "[this], порог 30: слабых " << orbit.CountWeak() << "\n";
    orbit.SetWeakThreshold(60);
    std::cout << "[this], порог 60: слабых " << orbit.CountWeak() << "\n";

    // 16. list, map, array, span
    std::cout << "\n--- 16. list, map, array, span ---\n";
    orbit.RequestRepair("Лаборатория-Б");
    orbit.RequestRepair("Жилой отсек-Б");
    orbit.RequestRepair("Реактор-Г");
    orbit.RequestRepair("Жилой отсек-Б"); // повторно: в очереди уже есть
    std::cout << "очередь ремонта (list): ";
    printAll(orbit.GetRepairQueue());
    orbit.CompleteRepair("Жилой отсек-Б"); // выход из середины очереди
    std::cout << "после ремонта среднего: ";
    printAll(orbit.GetRepairQueue());
    std::cout << "потребление по модулям (map, по алфавиту):\n";
    for (const auto& [moduleName, moduleLoad] : orbit.ConsumptionByModule())
    {
        std::cout << "  " << moduleName << ": " << moduleLoad << "\n";
    }
    enum class Shift { eMorning, eDay, eNight };
    const std::array<Energy, 3> POWER_LIMIT{ Energy{ 80 }, Energy{ 120 }, Energy{ 60 } }; // ровно три смены
    const Energy orbitLoad = orbit.GetConsumption();
    const auto exceeded = std::ranges::count_if(POWER_LIMIT, [&orbitLoad](Energy limitValue) {
        return orbitLoad > limitValue;
    });
    std::cout << "лимит дневной смены: " << POWER_LIMIT[static_cast<std::size_t>(Shift::eDay)]
              << "; потребление " << orbitLoad << " превышает лимит в " << exceeded << " сменах из 3\n";
    const std::vector<Energy> samples{ Energy{ 10 }, Energy{ 20 }, Energy{ 30 } };
    std::cout << "Total (span из array):  " << Total(POWER_LIMIT) << "\n";
    std::cout << "Total (span из vector): " << Total(samples)
              << ", первые два: " << Total(std::span{ samples }.first(2)) << "\n";

    // 17. std::variant и std::visit
    std::cout << "\n--- 17. std::variant и std::visit ---\n";
    const std::vector<RepairMethod> plans{
        ByCrew{ "Иванов", Energy{ 40 } },
        ByDrone{ 7, Energy{ 15 } },
        Replacement{ "запасной реактор" },
    };
    for (const RepairMethod& plan : plans)
    {
        std::visit(Overloaded{
            [](const ByCrew& crew) {
                std::cout << "силами экипажа: " << crew.engineer << ", затраты " << crew.cost << "\n";
            },
            [](const ByDrone& drone) {
                std::cout << "дроном №" << drone.droneId << ", затраты " << drone.cost << "\n";
            },
            [](const Replacement& replacement) {
                std::cout << "замена на: " << replacement.spareName << "\n";
            },
        }, plan);
    }
    Energy spent;
    for (const RepairMethod& plan : plans)
    {
        // обобщённая лямбда в visit: поле cost есть не у каждого варианта
        std::visit([&spent](const auto& concrete) {
            if constexpr (requires { concrete.cost; })
            {
                spent += concrete.cost;
            }
        }, plan);
    }
    std::cout << "Затраты энергии на ремонт: " << spent << "\n";
    if (const auto* drone = std::get_if<ByDrone>(&plans[1]))
    {
        std::cout << "get_if нашёл дрона №" << drone->droneId << "\n";
    }

    // 18. std::function в поле
    std::cout << "\n--- 18. std::function в поле ---\n";
    RepairPlanner planner{ [](int damage) { return Energy{ damage * 2 }; } };
    std::cout << "экипаж: повреждение 30 -> " << planner.CostFor(30)
              << ", 80 -> " << planner.CostFor(80) << "\n";
    planner.SetPolicy([](int damage) { return std::min(Energy{ damage }, Energy{ 50 }); });
    std::cout << "дрон:   повреждение 30 -> " << planner.CostFor(30)
              << ", 80 -> " << planner.CostFor(80) << "\n";

    // 19. Обобщённая лямбда с разными типами
    std::cout << "\n--- 19. Обобщённая лямбда ---\n";
    std::cout << "vector<string>:  ";
    printAll(names);
    std::cout << "list<string>:    ";
    printAll(orbit.GetRepairQueue());
    std::cout << "array<Energy>:   ";
    printAll(POWER_LIMIT);
    auto printVector = []<typename T>(const std::vector<T>& values)
    {
        std::cout << "вектор из " << values.size() << " элементов, первый: " << values.front() << "\n";
    };
    printVector(samples); // T = Energy
    printVector(names);   // T = std::string

    // 20. Удаление: erase_if и remove_if + erase
    std::cout << "\n--- 20. Удаление: erase_if, remove_if ---\n";
    std::cout << "модулей до удаления: " << orbit.ModuleNames().size() << "\n";
    const std::size_t removed = orbit.RemoveBroken();
    std::cout << "удалено сломанных (erase_if): " << removed
              << ", осталось " << orbit.ModuleNames().size() << "\n";
    const auto tail = std::ranges::remove_if(names, [](const std::string& name) {
        return name.starts_with("Жилой");
    });
    names.erase(tail.begin(), tail.end());
    std::cout << "названия без жилых (remove_if + erase): ";
    printAll(names);

    std::cout << "\n===== Конец демонстрации =====\n";
    return 0;
}
