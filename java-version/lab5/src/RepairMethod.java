package station;

/**
 * Способ ремонта: закрытый (sealed) набор вариантов, у каждого свои данные.
 * Аналог std::variant из C++: компилятор проверяет, что switch обработал каждый вариант.
 */
public sealed interface RepairMethod permits RepairMethod.ByCrew, RepairMethod.ByDrone, RepairMethod.Replacement {
    /** Ремонт силами экипажа: кто чинит и сколько энергии затрачено. */
    record ByCrew(String engineer, Energy cost) implements RepairMethod {
    }

    /** Ремонт дроном: номер дрона и затраты энергии. */
    record ByDrone(int droneId, Energy cost) implements RepairMethod {
    }

    /** Замена модуля запасным: затрат энергии на ремонт нет. */
    record Replacement(String spareName) implements RepairMethod {
    }
}
