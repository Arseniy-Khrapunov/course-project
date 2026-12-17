# Симулятор управления космической станцией

Курсовой проект. Текстовая игра, где игрок управляет космической станцией.

**Студент:** Храпунов Арсений Алексеевич, группа ПИ-53
**Преподаватель:** Рахманин Данила Сергеевич, Троицкий Виктор Сергеевич

## Что делает программа

Игрок запускает игру и получает базовую станцию. На каждом ходу он видит отчёт:
сколько осталось энергии, еды и кислорода, в каком состоянии модули и экипаж.
Потом вводит команду — построить отсек, отправить инженера чинить реактор,
дать экипажу отдохнуть. Если вовремя не реагировать на поломки и нехватку
ресурсов, станция может выйти из строя, и игра закончится.

Цель — продержаться как можно дольше.

## Наследование

- `Module` — базовый класс. Наследники: `LivingModule`, `Laboratory`, `Reactor`.
- `CrewMember` — базовый класс. Наследники: `Engineer`, `Scientist`, `Doctor`.
- `Resource` — ресурсы (еда, энергия, кислород).
- `Event` — события (метеорит, поломка).
- `Station` — главный класс, хранит модули и экипаж.

## Две версии

Сначала пишу на C++, потом на Java. Это две отдельные программы
с одинаковой логикой.

| Версия | Папка | Статус |
|---|---|---|
| C++ | `cpp-version/` | В работе |
| Java | `java-version/` | В работе |

## Структура

```text
space-station-simulator/
├── cpp-version/     — C++ версия
├── java-version/    — Java версия
├── docs/            — документация
└── data/            — данные
```

## Как собрать и запустить

### C++

```bash
cd cpp-version
g++ src/*.cpp -Iinclude -o station
./station
```

### Java

```bash
cd java-version
javac -d build src/main/java/com/station/*.java
java -cp build com.station.Main
```

## Что нужно

- C++17 или новее
- JDK 17 или новее
- g++ и javac


## Лабораторная работа 2. Классы, агрегация и композиция

### Сборка и запуск

```bash
cd cpp-version/lab2
g++ -std=c++17 -Iinclude src/Module.cpp src/Crew.cpp src/Station.cpp src/main.cpp -o lab2
./lab2
```

## Лабораторная работа 3. Java-версия

### Сборка и запуск

```bash
cd java-version/lab3
javac -d out src/*.java
java -cp out Main
```

## C++ версия (умные указатели)

### Сборка и запуск

```bash
cd cpp-version/lab3
g++ -std=c++17 -Iinclude src/Module.cpp src/Crew.cpp src/Station.cpp src/main.cpp -o lab3
./lab3
```

## Лабораторная работа 6. Статический полиморфизм

Требуется компилятор с поддержкой C++20.

### Часть 1. C++

```bash
cd cpp-version/lab5
g++ -std=c++20 -Wall -Wextra -Iinclude src/*.cpp -o lab6
./lab6
```

### Часть 2. Java

Требуется JDK 16 или новее.

```bash
cd java-version/lab5
javac -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

## Лабораторная работа 7. Контейнеры, алгоритмы и лямбда-функции

Требуется компилятор с поддержкой C++20 (для Java — JDK 21: нужны switch по образцу для sealed-интерфейса).

### Часть 1. C++

```bash
cd cpp-version/lab5
g++ -std=c++20 -Wall -Wextra -Iinclude src/*.cpp -o lab7
./lab7
```

### Часть 2. Java

```bash
cd java-version/lab5
javac -d out src/*.java
java -Dstdout.encoding=UTF-8 -cp out Main
```

