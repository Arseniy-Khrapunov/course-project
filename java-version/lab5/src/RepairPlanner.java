package station;

import java.util.function.Function;

/**
 * Рассчитывает затраты энергии на ремонт. Правило расчёта хранится в поле типа Function
 * и задаётся лямбдой; его можно заменить во время работы (аналог std::function в C++).
 */
public class RepairPlanner {
    private Function<Integer, Energy> policy; // принимает величину повреждения, возвращает затраты

    public RepairPlanner(Function<Integer, Energy> policy) {
        this.policy = policy;
    }

    public void setPolicy(Function<Integer, Energy> policy) {
        this.policy = policy;
    }

    public Energy costFor(int damage) {
        return policy.apply(damage);
    }
}
