import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collection;
import java.util.List;
import java.util.Map;

import station.BaseModule;
import station.BoostPower;
import station.Crew;
import station.DeadCrewException;
import station.Dock;
import station.EconomyPower;
import station.EmptyObjectException;
import station.InvalidDamageException;
import station.InvalidStrengthException;
import station.LabModule;
import station.LivingModule;
import station.ModuleBrokenException;
import station.ReactorModule;
import station.RepairMethod;
import station.RepairPlanner;
import station.StandardPower;
import station.Station;
import station.Switchable;
import station.Energy;
import station.Statistics;
import station.SwitchPanel;

public class Main {
    public static void main(String[] args) {
        System.out.println("===== ЛР 5. Java-версия =====");

        LabModule lab = new LabModule("Лаборатория", 90, new Dock("B-2"), "биология");
        ReactorModule reactor = new ReactorModule("Реактор-1", 100, new Dock("R-1"), 120);
        LivingModule living = new LivingModule("Жилой отсек", 100, new Dock("A-1"), 4);

        System.out.println("\n--- 1. Интерфейс Switchable ---");
        emergencyShutdown(lab);
        emergencyShutdown(reactor);
        System.out.println("lab.isOn(): " + lab.isOn() + ", reactor.isOn(): " + reactor.isOn());

        System.out.println("\n--- 2. extends + implements ---");
        BaseModule asModule = lab;
        Switchable asDevice = lab;
        System.out.println("Как BaseModule: " + asModule.getName() + " [" + asModule.getSerial() + "]");
        System.out.println("Как Switchable: включена = " + asDevice.isOn());

        System.out.println("\n--- 3. Раннее и позднее связывание ---");
        try {
            lab.switchOn();
        } catch (ModuleBrokenException e) {
            System.out.println("  Не удалось включить: " + e.getMessage());
        }
        System.out.println("LabModule.kindName():            " + LabModule.kindName());
        System.out.println("asModule.kindName() (BaseModule): " + asModule.kindName()
                + "   <- раннее: static, по типу переменной");
        System.out.println("asModule.describe():\n  " + asModule.describe()
                + "\n   ^ позднее: обычный метод, по настоящему типу объекта");

        System.out.println("\n--- 4. instanceof и Comparable ---");
        trySwitchOff(living);
        trySwitchOff(lab);
        BaseModule[] modules = { reactor, living, lab };
        Arrays.sort(modules); // сортировка знает только о Comparable
        System.out.print("Модули по названию:");
        for (BaseModule m : modules) {
            System.out.print(" " + m.getName() + ";");
        }
        System.out.println();

        System.out.println("\n--- 5. Конфигурирование станции ---");
        Station station = new Station("МКС-1", new StandardPower()); // статически
        station.addModule(new ReactorModule("Реактор-2", 100, new Dock("R-2"), 120));
        ReactorModule spare = new ReactorModule("Резервный реактор", 100, new Dock("R-3"), 80);
        spare.damage(100); // сломан
        station.addModule(spare);
        station.addModule(new LivingModule("Жилой отсек-2", 100, new Dock("A-2"), 4));
        station.addModule(new LabModule("Лаборатория-2", 95, new Dock("B-3"), "химия"));
        station.report();
        station.setPolicy(new EconomyPower()); // динамически
        System.out.println("Энергобаланс: " + station.getTotalPower());
        station.setPolicy(new BoostPower());
        System.out.println("Энергобаланс: " + station.getTotalPower());
        station.setPolicy(new StandardPower());
        station.switchOffAll();
        System.out.println("Энергобаланс после отключения: " + station.getTotalPower());
        station.switchOnAll();
        System.out.println("Энергобаланс после запуска: " + station.getTotalPower());

        System.out.println("\n--- 6. Исключения ---");
        System.out.println("[6.1 нарушение правила при создании]");
        try {
            new LabModule("Брак", -10, new Dock("T-2"), "химия");
            System.out.println("  сюда управление не дойдёт");
        } catch (InvalidStrengthException e) {
            System.out.println("  Перехвачено нарушение правила: " + e.getMessage());
            System.out.println("  Выдано номеров: " + BaseModule.getCreatedCount()
                    + " (номер неудавшегося модуля не потрачен)");
        }

        System.out.println("[6.2 отрицательный урон]");
        try {
            living.damage(20);
            System.out.println("  урон 20 нанесён, прочность " + living.getStrength());
            living.damage(-5);
        } catch (InvalidDamageException e) {
            System.out.println("  Перехвачено нарушение правила: " + e.getMessage());
        }

        System.out.println("[6.3 сломанный реактор: перехват, ремонт и повтор, finally]");
        reactor.damage(100);
        switchOnWithRepair(reactor);

        System.out.println("[6.4 пустой модуль]");
        try {
            station.addModule(null);
        } catch (EmptyObjectException e) {
            System.out.println("  Перехвачено нарушение правила: " + e.getMessage());
        }

        System.out.println("[6.5 погибший член экипажа]");
        Crew engineer = new Crew("Иванов", Crew.Role.ENGINEER);
        station.addCrew(engineer);
        try {
            engineer.wound();
            engineer.heal();
            engineer.kill();
            engineer.heal();
        } catch (DeadCrewException e) {
            System.out.println("  Перехвачено нарушение правила: " + e.getMessage());
        }
		System.out.println("\n===== ЛР 6. Статический полиморфизм =====");

        System.out.println("\n--- 7. Перегрузка findModule ---");
        final int labNumber = 7;

        System.out.println("по названию: "
                + station.findModule("Лаборатория-2").orElse("не найден"));

        System.out.println("по номеру " + labNumber + ": "
                + station.findModule(labNumber).orElse("не найден"));

        System.out.println("по названию: "
                + station.findModule("Несуществующий").orElse("не найден"));

        // lab.inventoryNumber(); // ошибка компиляции: метод доступен только внутри пакета station

        System.out.println("\n--- 8. Операторов нет: методы plus, times, compareTo, equals ---");

        Energy output = new Energy(120);
        Energy lamp = new Energy(15);
        Energy load = lamp.times(3).plus(new Energy(5));

        System.out.println("lamp.times(3).plus(5) = " + load);
        System.out.println("lamp.compareTo(output) < 0: "
                + (lamp.compareTo(output) < 0));

        System.out.println("lamp == new Energy(15): " + (lamp == new Energy(15))
                + ", lamp.equals(new Energy(15)): " + lamp.equals(new Energy(15)));

        LabModule twin = new LabModule(
                "Лаборатория", 70, new Dock("L-9"), "химия");

        System.out.println("lab == twin: " + (lab == twin)
                + ", lab.equals(twin): " + lab.equals(twin));

        System.out.println("\n--- 9. Вывод: toString() вместо operator<< ---");

        System.out.println("Energy: " + output);

        BaseModule asBase = reactor;
        System.out.println("BaseModule -> " + asBase);

        System.out.println("\n--- 10. Обобщённый метод percent ---");

        Energy production = station.getProduction();
        Energy consumption = station.getConsumption();

        System.out.println("Производство: " + production
                + ", потребление: " + consumption);

        System.out.println("Нагрузка станции: "
                + Statistics.percent(consumption.units(), production.units()) + " %");

        System.out.println("Доля 1.5 из 6.0: "
                + Statistics.percent(1.5, 6.0) + " %");

        System.out.println("percent(3, 12.0): "
                + Statistics.percent(3, 12.0)
                + " %   <- в Java компилируется (T = Number), в C++ это ошибка");

        try {
            Statistics.percent(5, 0);
        } catch (IllegalArgumentException e) {
            System.out.println(" Перехвачено: " + e.getMessage());
        }

        // Statistics.percent("3", "12"); // не скомпилируется: String не Number

        System.out.println("\n--- 11. Обобщённый класс SwitchPanel ---");

        SwitchPanel<LabModule> labs = new SwitchPanel<>();

        labs.add(new LabModule(
                "Лаборатория-А", 90, new Dock("P-1"), "физика"));

        labs.add(new LabModule(
                "Лаборатория-Б", 85, new Dock("P-2"), "химия"));

        labs.get(1).writeLog("опыт №1");
        labs.get(1).switchOff();

        System.out.println("labs: включено "
                + labs.countOn() + " из " + labs.size());

        SwitchPanel<ReactorModule> reactors = new SwitchPanel<>();

        reactors.add(new ReactorModule(
                "Реактор-А", 100, new Dock("P-3"), 90));

        System.out.println("Один и тот же класс во время работы: "
                + (labs.getClass() == reactors.getClass()) + " (T стирается)");

        SwitchPanel<Switchable> everything = new SwitchPanel<>();

        everything.takeAll(labs);
        everything.takeAll(reactors);

        System.out.println("everything: " + everything.size()
                + ", labs: " + labs.size()
                + ", reactors: " + reactors.size());

        everything.switchAllOff();

        System.out.println("everything: включено "
                + everything.countOn() + " из " + everything.size());

        // SwitchPanel<LivingModule> bad; // не скомпилируется: LivingModule не реализует Switchable

        System.out.println("\n===== ЛР 7. Контейнеры, Stream API и лямбда-выражения =====");

        System.out.println("\n--- 12. Контейнер ArrayList и сортировка ---");
        Station orbit = new Station("Орбита-2", new StandardPower());
        List<BaseModule> batch = new ArrayList<>(); // модули разных видов: ссылки, умные указатели не нужны
        batch.add(new LivingModule("Жилой отсек-А", 95, new Dock("1"), 3));
        batch.add(new LabModule("Лаборатория-Б", 40, new Dock("2"), "химия"));
        batch.add(new ReactorModule("Реактор-В", 100, new Dock("3"), 100));
        batch.add(new LabModule("Лаборатория-А", 85, new Dock("4"), "физика"));
        batch.add(new LivingModule("Жилой отсек-Б", 25, new Dock("5"), 2));
        batch.add(new ReactorModule("Реактор-Г", 100, new Dock("6"), 60));
        batch.get(batch.size() - 1).damage(100); // последний реактор сломан
        batch.forEach(orbit::addModule);         // ссылка на метод вместо лямбды m -> orbit.addModule(m)
        System.out.print("порядок добавления: ");
        printAll(orbit.moduleSummaries());
        orbit.sortByName();
        System.out.print("по названию:        ");
        printAll(orbit.moduleSummaries());
        orbit.sortByStrength();
        System.out.print("по прочности:       ");
        printAll(orbit.moduleSummaries());

        System.out.println("\n--- 13. Поиск: findFirst, min, max ---");
        System.out.println("findFirst (по названию): " + orbit.findModule("Лаборатория-А").orElse("не найден"));
        System.out.println("findFirst (нет такого):  " + orbit.findModule("Склад").orElse("не найден"));
        System.out.println("самый слабый (min):  " + orbit.weakestModule().orElse("нет модулей"));
        System.out.println("самый прочный (max): " + orbit.strongestModule().orElse("нет модулей"));

        System.out.println("\n--- 14. map, copy, filter, anyMatch, remove ---");
        List<String> names = new ArrayList<>(orbit.moduleNames()); // map + копия: список изменяемый
        System.out.print("названия (map):          ");
        printAll(names);
        List<String> archive = new ArrayList<>(names); // копия целиком
        System.out.print("копия (new ArrayList):   ");
        printAll(archive);
        System.out.print("лаборатории (filter):    ");
        printAll(orbit.namesStartingWith("Лаборатория"));
        System.out.println("есть сломанные (anyMatch): " + orbit.hasBrokenModule());
        System.out.print("потребители (filter + map): ");
        printAll(orbit.consumerNames());
        archive.remove("Реактор-Г");
        System.out.print("после remove:            ");
        printAll(archive);

        System.out.println("\n--- 15. Захват переменных ---");
        int limit = 50;
        long byValue = orbit.countIf(module -> module.getStrength() < limit); // захвачено значение 50
        System.out.println("лямбда захватила значение limit = 50: " + byValue + " модулей слабее");
        // limit = 90; // ошибка компиляции: variable used in lambda expression should be final or effectively final
        int[] boundary = { 50 }; // массив — ссылка; сама переменная boundary не меняется
        long byBoundary = orbit.countIf(module -> module.getStrength() < boundary[0]);
        boundary[0] = 90;        // меняем содержимое массива, а не переменную
        System.out.println("через массив (содержимое меняется): "
                + orbit.countIf(module -> module.getStrength() < boundary[0]) + " модулей слабее (было " + byBoundary + ")");
        orbit.setWeakThreshold(30);
        System.out.println("this, порог 30: слабых " + orbit.countWeak());
        orbit.setWeakThreshold(60);
        System.out.println("this, порог 60: слабых " + orbit.countWeak());

        System.out.println("\n--- 16. LinkedList, TreeMap, массив, subList ---");
        orbit.requestRepair("Лаборатория-Б");
        orbit.requestRepair("Жилой отсек-Б");
        orbit.requestRepair("Реактор-Г");
        orbit.requestRepair("Жилой отсек-Б"); // повторно: в очереди уже есть
        System.out.print("очередь ремонта (LinkedList): ");
        printAll(orbit.getRepairQueue());
        orbit.completeRepair("Жилой отсек-Б"); // выход из середины очереди
        System.out.print("после ремонта среднего:       ");
        printAll(orbit.getRepairQueue());
        System.out.println("потребление по модулям (TreeMap, по алфавиту):");
        for (Map.Entry<String, Energy> entry : orbit.consumptionByModule().entrySet()) {
            System.out.println("  " + entry.getKey() + ": " + entry.getValue());
        }
        Energy[] powerLimit = { new Energy(80), new Energy(120), new Energy(60) }; // ровно три смены
        Energy orbitLoad = orbit.getConsumption();
        long exceeded = Arrays.stream(powerLimit).filter(l -> orbitLoad.compareTo(l) > 0).count();
        System.out.println("лимит дневной смены: " + powerLimit[Shift.DAY.ordinal()]
                + "; потребление " + orbitLoad + " превышает лимит в " + exceeded + " сменах из 3");
        List<Energy> samples = List.of(new Energy(10), new Energy(20), new Energy(30));
        System.out.println("total (массив): " + total(Arrays.asList(powerLimit)));
        System.out.println("total (список): " + total(samples)
                + ", первые два (subList — представление части): " + total(samples.subList(0, 2)));

        System.out.println("\n--- 17. sealed interface и switch вместо variant ---");
        List<RepairMethod> plans = List.of(
                new RepairMethod.ByCrew("Иванов", new Energy(40)),
                new RepairMethod.ByDrone(7, new Energy(15)),
                new RepairMethod.Replacement("запасной реактор"));
        for (RepairMethod plan : plans) {
            System.out.println(describe(plan));
        }
        Energy spent = Energy.ZERO;
        for (RepairMethod plan : plans) {
            spent = spent.plus(costOf(plan));
        }
        System.out.println("Затраты энергии на ремонт: " + spent);
        if (plans.get(1) instanceof RepairMethod.ByDrone drone) {
            System.out.println("instanceof нашёл дрона №" + drone.droneId());
        }

        System.out.println("\n--- 18. Function в поле ---");
        RepairPlanner planner = new RepairPlanner(damage -> new Energy(damage * 2));
        System.out.println("экипаж: повреждение 30 -> " + planner.costFor(30) + ", 80 -> " + planner.costFor(80));
        planner.setPolicy(damage -> new Energy(Math.min(damage, 50)));
        System.out.println("дрон:   повреждение 30 -> " + planner.costFor(30) + ", 80 -> " + planner.costFor(80));

        System.out.println("\n--- 19. Вместо обобщённой лямбды — обобщённый метод ---");
        System.out.print("List<String>:        ");
        printAll(names);
        System.out.print("LinkedList<String>:  ");
        printAll(orbit.getRepairQueue());
        System.out.print("List<Energy>:        ");
        printAll(Arrays.asList(powerLimit));
        printFirst(samples); // T = Energy
        printFirst(names);   // T = String

        System.out.println("\n--- 20. Удаление: removeIf ---");
        System.out.println("модулей до удаления: " + orbit.moduleNames().size());
        int removed = orbit.removeBroken();
        System.out.println("удалено сломанных (removeIf): " + removed + ", осталось " + orbit.moduleNames().size());
        names.removeIf(n -> n.startsWith("Жилой"));
        System.out.print("названия без жилых (removeIf): ");
        printAll(names);

        System.out.println("\n===== Конец демонстрации =====");
    }

    /** Работает через интерфейс и не знает, какой именно класс перед ней. */
    private static void emergencyShutdown(Switchable device) {
        if (device.isOn()) {
            device.switchOff();
        }
    }

    /** Проверка типа: отключить можно только то, что реализует Switchable. */
    private static void trySwitchOff(BaseModule module) {
        if (module instanceof Switchable device) {
            device.switchOff();
        } else {
            System.out.println("  " + module.getName() + ": отключить нельзя — не реализует Switchable");
        }
    }

    /** Исключение перехватывается там, где понятно, что делать: починить и повторить. */
    private static void switchOnWithRepair(BaseModule module) {
        if (!(module instanceof Switchable device)) {
            return;
        }
        try {
            device.switchOn();
        } catch (ModuleBrokenException e) {
            System.out.println("  Ошибка: " + e.getMessage() + " — ремонтируем и повторяем");
            module.repair();
            try {
                device.switchOn();
            } catch (ModuleBrokenException again) {
                System.out.println("  Не удалось и после ремонта: " + again.getMessage());
            }
        } finally {
            System.out.println("  [finally] попытка включения завершена: " + module.getName());
        }
    }

    enum Shift { MORNING, DAY, NIGHT }

    /** Обобщённый метод: одна запись печатает любую коллекцию (обобщённых лямбд в Java нет). */
    private static <T> void printAll(Collection<T> items) {
        for (T item : items) {
            System.out.print(item + "; ");
        }
        System.out.println();
    }

    private static <T> void printFirst(List<T> values) {
        System.out.println("список из " + values.size() + " элементов, первый: " + values.get(0));
    }

    private static Energy total(Collection<Energy> amounts) {
        return amounts.stream().reduce(Energy.ZERO, Energy::plus);
    }

    /** switch по sealed-интерфейсу: компилятор проверяет, что обработаны все варианты. */
    private static String describe(RepairMethod plan) {
        return switch (plan) {
            case RepairMethod.ByCrew crew -> "силами экипажа: " + crew.engineer() + ", затраты " + crew.cost();
            case RepairMethod.ByDrone drone -> "дроном №" + drone.droneId() + ", затраты " + drone.cost();
            case RepairMethod.Replacement replacement -> "замена на: " + replacement.spareName();
        };
    }

    private static Energy costOf(RepairMethod plan) {
        return switch (plan) {
            case RepairMethod.ByCrew crew -> crew.cost();
            case RepairMethod.ByDrone drone -> drone.cost();
            case RepairMethod.Replacement replacement -> Energy.ZERO;
        };
    }
}
