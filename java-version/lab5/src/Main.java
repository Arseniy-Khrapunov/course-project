import java.util.Arrays;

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
}
