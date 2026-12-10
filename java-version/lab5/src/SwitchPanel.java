package station;

import java.util.ArrayList;
import java.util.List;

/**
 * Панель управления однотипными устройствами.
 * Ограничение T extends Switchable проверяется при компиляции.
 */
public class SwitchPanel<T extends Switchable> {
    private final List<T> items = new ArrayList<>();

    public void add(T item) {
        items.add(item);
    }

    public T get(int index) {
        return items.get(index);
    }

    public int size() {
        return items.size();
    }

    public int countOn() {
        int count = 0;

        for (T item : items) {
            if (item.isOn()) {
                count++;
            }
        }

        return count;
    }

    public void switchAllOff() {
        for (T item : items) {
            item.switchOff();
        }
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(items);
        items.clear();
        return released;
    }

    public <U extends T> void takeAll(SwitchPanel<U> other) {
        items.addAll(other.releaseAll());
    }
}