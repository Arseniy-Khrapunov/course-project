package station;

/**
 * Значимый класс: количество единиц энергии.
 * В Java нет перегрузки операторов, поэтому вместо + и * - методы plus и times.
 * record автоматически создаёт конструктор, equals и hashCode.
 */
public record Energy(int units) implements Comparable<Energy> {
    public static final Energy ZERO = new Energy(0);

    public Energy plus(Energy other) {
        return new Energy(units + other.units);
    }

    public Energy times(int factor) {
        return new Energy(units * factor);
    }

    @Override
    public int compareTo(Energy other) {
        return Integer.compare(units, other.units);
    }

    @Override
    public String toString() {
        return units + " ед.";
    }
}