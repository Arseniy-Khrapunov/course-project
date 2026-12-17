package station;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.Optional;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Station {
    private final String name;
    private final List<BaseModule> modules = new ArrayList<>(); // композиция
    private final List<Crew> crew = new ArrayList<>();          // агрегация
    private PowerPolicy policy; // объект поведения (конфигурирование)
    private final LinkedList<String> repairQueue = new LinkedList<>(); // очередь ремонта: выходят из середины
    private int weakThreshold = 30; // прочность ниже порога считается «слабой»

    /** Статическое конфигурирование: политика задаётся при создании. */
    public Station(String name, PowerPolicy policy) {
        if (policy == null) {
            throw new EmptyObjectException("политика энергопотребления");
        }
        this.name = name;
        this.policy = policy;
        System.out.println("[Station] Станция " + name + " создана (режим: " + policy.getName() + ").");
    }

    /** Динамическое конфигурирование: политику можно заменить во время работы. */
    public void setPolicy(PowerPolicy policy) {
        if (policy == null) {
            throw new EmptyObjectException("политика энергопотребления"); // старая политика цела
        }
        this.policy = policy;
        System.out.println("[Station] Режим энергопотребления: " + policy.getName());
    }

    public void addModule(BaseModule module) {
        if (module == null) {
            throw new EmptyObjectException("модуль"); // раньше: сообщение и return
        }
        modules.add(module);
        System.out.println("[Station] Модуль " + module.getName() + " добавлен на станцию.");
    }

    public void addCrew(Crew c) {
        if (c == null) {
            throw new EmptyObjectException("член экипажа"); // раньше: сообщение и return
        }
        crew.add(c);
        System.out.println("[Station] " + c.getName() + " зачислен в экипаж.");
    }

    public int getTotalPower() {
        int production = 0;
        int consumption = 0;
        for (BaseModule m : modules) {
            int balance = m.getPowerBalance(); // позднее связывание
            if (balance > 0) {
                production += balance;
            } else {
                consumption += -balance;
            }
        }
        return production - policy.adjustedConsumption(consumption); // потребление считает объект поведения
    }

    /** Проверка типа: отключается только то, что реализует Switchable. */
    public void switchOffAll() {
        System.out.println("[Station] Аварийное отключение:");
        for (BaseModule m : modules) {
            if (m instanceof Switchable device) {
                device.switchOff();
            } else {
                System.out.println("  " + m.getName() + ": не отключается (нет Switchable)");
            }
        }
    }

    /** Сломанные модули пропускает; finally выполняется при любом исходе. */
    public void switchOnAll() {
        System.out.println("[Station] Запуск систем:");
        for (BaseModule m : modules) {
            if (m instanceof Switchable device) {
                try {
                    device.switchOn();
                } catch (ModuleBrokenException e) {
                    System.out.println("  пропущен (" + e.getMessage() + ")");
                } finally {
                    System.out.println("  [finally] попытка включения завершена: " + m.getName());
                }
            }
        }
    }
	    /**
     * Возвращает суммарное производство энергии.
     */
    public Energy getProduction() {
        return modules.stream()
                .map(BaseModule::getPowerBalance)
                .filter(balance -> balance > 0)
                .map(Energy::new)
                .reduce(Energy.ZERO, Energy::plus);
    }

    /**
     * Возвращает суммарное потребление энергии.
     */
    public Energy getConsumption() {
        return modules.stream()
                .map(BaseModule::getPowerBalance)
                .filter(balance -> balance < 0)
                .map(balance -> new Energy(-balance))
                .reduce(Energy.ZERO, Energy::plus);
    }

    /**
     * Поиск модуля по названию.
     */
    public Optional<String> findModule(String name) {
        return modules.stream()
                .filter(m -> m.getName().equals(name))
                .findFirst()
                .map(BaseModule::describe); // «не найден» — пустой Optional, а не ошибка
    }

    /**
     * Поиск модуля по инвентарному номеру.
     */
    public Optional<String> findModule(int inventoryNumber) {
        return modules.stream()
                .filter(m -> m.inventoryNumber() == inventoryNumber) // метод пакета: из Main он недоступен
                .findFirst()
                .map(BaseModule::describe);
    }
    public void report() {
        System.out.println("\n=== Станция " + name + " (режим: " + policy.getName() + ") ===");
        System.out.println("Модулей: " + modules.size());
        for (BaseModule m : modules) {
            System.out.println(" - " + m.describe());
        }
        System.out.println("Экипаж: " + crew.size());
        for (Crew c : crew) {
            System.out.println(" - " + c.getName());
        }
        System.out.println("Энергобаланс: " + getTotalPower());
        System.out.println("=====================");
    }

    // ---- ЛР 7: коллекции, Stream API и лямбда-выражения ----

    /** Естественный порядок модулей задаёт compareTo из ЛР 5. */
    public void sortByName() {
        modules.sort(Comparator.naturalOrder());
    }

    public void sortByStrength() {
        modules.sort(Comparator.comparingInt(BaseModule::getStrength).reversed());
    }

    public Optional<String> weakestModule() {
        return modules.stream().min(Comparator.comparingInt(BaseModule::getStrength)).map(BaseModule::getName);
    }

    public Optional<String> strongestModule() {
        return modules.stream().max(Comparator.comparingInt(BaseModule::getStrength)).map(BaseModule::getName);
    }

    public List<String> moduleNames() {
        return modules.stream().map(BaseModule::getName).toList();
    }

    public List<String> moduleSummaries() {
        return modules.stream().map(m -> m.getName() + " (" + m.getStrength() + ")").toList();
    }

    public List<String> namesStartingWith(String prefix) {
        return moduleNames().stream().filter(n -> n.startsWith(prefix)).toList();
    }

    /** filter и map ленивые: вычисление происходит в toList(). */
    public List<String> consumerNames() {
        return modules.stream()
                .filter(m -> m.getPowerBalance() < 0)
                .map(BaseModule::getName)
                .toList();
    }

    /** TreeMap хранит ключи по порядку; merge: нет ключа — положить, есть — сложить. */
    public Map<String, Energy> consumptionByModule() {
        Map<String, Energy> result = new TreeMap<>();
        for (BaseModule m : modules) {
            if (m.getPowerBalance() < 0) {
                result.merge(m.getName(), new Energy(-m.getPowerBalance()), Energy::plus);
            }
        }
        return result;
    }

    public boolean hasBrokenModule() {
        return modules.stream().anyMatch(BaseModule::isBroken);
    }

    /** removeIf удаляет по условию-лямбде; возвращает, сколько модулей удалено. */
    public int removeBroken() {
        int before = modules.size();
        modules.removeIf(BaseModule::isBroken);
        return before - modules.size();
    }

    /** Условие приходит лямбдой из вызывающего кода. */
    public long countIf(Predicate<BaseModule> predicate) {
        return modules.stream().filter(predicate).count();
    }

    public void setWeakThreshold(int threshold) {
        weakThreshold = threshold;
    }

    /** Лямбда обращается к полю weakThreshold через this: захватывается весь объект станции. */
    public long countWeak() {
        return modules.stream().filter(m -> m.getStrength() < weakThreshold).count();
    }

    public void requestRepair(String moduleName) {
        if (!repairQueue.contains(moduleName)) { // в очереди уже есть?
            repairQueue.add(moduleName);
        }
    }

    public boolean completeRepair(String moduleName) {
        Optional<BaseModule> module = modules.stream().filter(m -> m.getName().equals(moduleName)).findFirst();
        if (module.isEmpty()) {
            return false; // такого модуля нет: обычный результат
        }
        module.get().repair();
        repairQueue.remove(moduleName); // убрать из очереди, из какого бы места она ни была
        return true;
    }

    public LinkedList<String> getRepairQueue() {
        return new LinkedList<>(repairQueue);
    }

    public String getName() { return name; }
}
