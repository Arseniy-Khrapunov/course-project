package station;

/**
 * Вспомогательный класс.
 * В Java функции вне классов не существуют,
 * поэтому метод percent объявлен static.
 */
public final class Statistics {
    private Statistics() {
    }

    /**
     * Какую долю (в процентах) part составляет от whole.
     * T extends Number позволяет использовать числовые типы.
     */
    public static <T extends Number> double percent(T part, T whole) {
        if (whole.doubleValue() == 0) {
            throw new IllegalArgumentException("percent: whole == 0");
        }

        return 100.0 * part.doubleValue() / whole.doubleValue();
    }
}