# Лабораторная работа 4 — полиморфизм и наследование (мини-мир «Небесные тела»)

**Вариант 18.** Мир **D. Небесные тела**: классы `Star`, `Planet`, `Moon`.
Индивидуальное задание: **подсчёт тел каждого типа через `dynamic_cast`**
(`CelestialCollection::countTypes()`).

Все величины в СИ: масса `M` — кг, радиус `R` — м, температура `T` — K,
периоды — с. Главная характеристика мира — ускорение силы тяжести на
поверхности: **g = G·M / R²**, G = 6.674e-11.

## Структура проекта

```text
lab4/
├── CMakeLists.txt              # цели lab4 (приложение) и lab4_tests (тесты)
├── include/
│   ├── celestial_body.hpp      # CelestialBody + Star, Planet, Moon
│   └── collection.hpp          # CelestialCollection
├── src/
│   ├── celestial_body.cpp      # реализация иерархии и операторов <<, >>
│   ├── collection.cpp          # реализация коллекции (правило пяти)
│   └── main.cpp                # демонстрация варианта 18
├── tests/
│   └── test_lab4.cpp           # Google Test, 20 тестов
└── README.md
```

## Контракт классов

```text
CelestialBody (абстрактный базовый класс)
│   metric() const = 0          — g = G·M/R², м/с²
│   print(std::ostream&) const = 0
│   read(std::istream&) = 0
│   clone() const = 0           — глубокая копия через указатель на базу
│   explicit operator double() const   — возвращает metric()
│   operator==(const CelestialBody&) const — равенство с точностью kEps = 1e-6
│   virtual ~CelestialBody()
│
├── Star(M, R, T)          → stellarClass()      — O B A F G K M по температуре
├── Planet(M, R, T)        → isHabitable()       — |T−290| < 60 K и g ∈ [5, 15]
└── Moon(M, R, T_orbit, T_rot) → tidallyLocked() — |T_orbit − T_rot| < eps·T_orbit

CelestialCollection — собственный динамический массив CelestialBody**
    add() / getSize() / at() / operator[] / remove() / totalMetric()
    countTypes() → {stars, planets, moons}   — инд. задание варианта 18
    правило пяти: dtor, copy-ctor, copy-assign, move-ctor, move-assign
```

### Почему методы именно такие

| Метод | Виртуальность | Обоснование |
|---|---|---|
| `metric()`, `print()`, `read()`, `clone()` | чисто виртуальные | у каждого мира своя формула и свой формат записи; без их реализации бессмысленно создавать объект — класс абстрактный |
| `~CelestialBody()` | виртуальный с реализацией | коллекция удаляет объекты через `CelestialBody*`; без него деструктор производного класса не вызвался бы (утечка/неопределённое поведение) |
| `operator double`, `operator==` | невиртуальные, определены один раз в базовому классе | операторы не могут быть виртуальными (не члены-функции объекта по типу аргумента); работают для всех наследников через `metric()` |
| `clone()` | чисто виртуальный | нужен для копирования коллекции без срезки объектов (правило пяти) |

### Конст-корректность

- `metric()`, `print()`, `stellarClass()`, `isHabitable()`, `tidallyLocked()`,
  `totalMetric()`, `countTypes()`, `getSize()`, `at() const`, геттеры — **const**:
  вычисляют результат и не меняют состояние объекта.
- `read()` **не const** — записывает поля; `operator>>` принимает
  `CelestialBody&` (нужен не-const доступ).
- Операторы сравнения и приведения к `double` — const: не меняют операндов.

### Владение объектами

- **Коллекция — единственный владелец** добавленных объектов: `add(CelestialBody*)`
  принимает владение, `remove()` и деструктор удаляют каждый объект **ровно один
  раз** через указатель на базовый класс (виртуальный деструктор гарантирует
  корректное удаление `Star`/`Planet`/`Moon`).
- В `main.cpp` объекты создаются через `std::make_unique`, добавляются в
  коллекцию через `get()` + `release()` — владение переходит коллекции, утечки нет.
- Полиморфные объекты везде передаются по ссылке/указателю — срезки нет.
- Копирование коллекции — глубокое (`clone()` каждого элемента), перемещение
  забираает массив и обнуляет источник.

## Формат ввода-вывода

**Ввод** (`operator>>` → `read()`): только значения полей в порядке таблицы мира,
метрика не подаётся — она вычисляется из полей:

```text
Star:   M R T              (например: 1.989e30 6.957e8 5778)
Planet: M R T
Moon:   M R T_orbit T_rot
```

Некорректные значения (M ≤ 0, R ≤ 0, T < 0, период ≤ 0 или нехватка полей)
ставят `failbit`; в конструкторах та же проверка бросает
`std::invalid_argument`.

**Вывод** (`operator<<` → `print()`): имя класса, поля, затем метрика:

```text
Star: M=1.989e+30 R=6.957e+08 T=5778 metric=274.269
Planet: M=5.972e+24 R=6.371e+06 T=288 metric=9.81953
Moon: M=7.342e+22 R=1.737e+06 T_orbit=2.36059e+06 T_rot=2.36059e+06 metric=1.62406
```

`print` и `read` симметричны: `read` читает ровно те поля, которые `print`
выводит до `metric=` (метрика — производная величина, поэтому на вход не
поддаётся). Сравнение вещественных чисел — только с точностью `kEps = 1e-6`.

## Чек-лист контракта

- ☑ базовый класс абстрактный (`metric()`, `print()`, `read()`, `clone()` — чисто виртуальные)
- ☑ у базового класса виртуальный деструктор
- ☑ общие методы объявлены `virtual`, переопределения помечены `override`
- ☑ методы, не меняющие объект, помечены `const`
- ☑ `operator<<` и `operator>>` — свободные функции, делегируют виртуальным `print()`/`read()`
- ☑ `operator double` возвращает `metric()`
- ☑ `operator==` сравнивает метрику с точностью `eps` (1e-6)
- ☑ у каждого наследника есть тип-специфичный метод (`stellarClass()`, `isHabitable()`, `tidallyLocked()`)
- ☑ коллекция хранит указатели на базовый класс и корректно удаляет объекты
- ☑ владение описано: коллекция — единственный владелец, удаление ровно один раз
- ☑ собственный динамический массив: реализованы деструктор, копирующий конструктор, копирующее и перемещающее присваивания (правило пяти)
- ☑ нет срезки: полиморфные объекты передаются по ссылке/указателю
- ☑ формат `print` и `read` согласован

## Сборка и тесты

Требования: CMake 3.20+, компилятор с C++20. Google Test подключается через
`FetchContent` (скачивается автоматически при конфигурации).

```bash
cmake -S lab4 -B lab4/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab4/build
ctest --test-dir lab4/build --output-on-failure
```

Демонстрация (после сборки спрашивает массу, радиус и температуру планеты):

```bash
./lab4/build/lab4
```

Флаги `-Wall -Wextra -Wpedantic` включены для всех целей, сборка идёт без
предупреждений.

### AddressSanitizer / LeakSanitizer

```bash
cmake -S lab4 -B lab4/build-asan -DLAB4_ENABLE_ASAN=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build lab4/build-asan
ctest --test-dir lab4/build-asan --output-on-failure
```

На Linux/macOS ASan включён по умолчанию; на Windows (MinGW) runtime может
отсутствовать, поэтому опция там выключена. В локальном MinGW-тулчейне
(`g++ 15.2`, Windows) библиотеки `libasan`/`libubsan` нет, поэтому утечки
дополнительно контролируются **счётчиком `CelestialBody::aliveCount()`**:
тесты `Lifetime.*` проверяют, что после удаления всех объектов (в том числе
через базовый указатель и после копирования/перемещения коллекции) счётчик
возвращается к исходному значению.

## Покрытие тестами

`tests/test_lab4.cpp` — **20 тестов Google Test**, все проходят:

| Сценарий из ТЗ | Тесты |
|---|---|
| метрика каждого из трёх классов | `Metric.StarKnownValue`, `Metric.PlanetKnownValue`, `Metric.MoonKnownValue` |
| тип-специфичный метод каждого класса | `TypeSpecific.StellarClass`, `TypeSpecific.PlanetIsHabitable`, `TypeSpecific.MoonTidallyLocked` |
| `dynamic_cast` к правильному типу → не `nullptr` | `DynamicCast.CorrectTypeReturnsNonNull` |
| `dynamic_cast` к неправильному типу → `nullptr` | `DynamicCast.WrongTypeReturnsNull` |
| суммарная метрика коллекции | `Collection.TotalMetricOfSeveralObjects` |
| подсчёт типов (инд. задание 18) | `Collection.CountTypesViaDynamicCast` |
| потоковый вывод содержит имя класса и поля | `Stream.OutputContainsClassNameAndFields` |
| потоковый ввод → ожидаемая метрика | `Stream.InputGivesExpectedMetric` |
| равенство/неравенство по метрике | `Comparison.EqualityByMetric` |
| `operator double` возвращает метрику | `Conversion.OperatorDoubleReturnsMetric` |
| граничные случаи: неверные размеры, пустая коллекция | `Boundary.InvalidSizesThrow`, `Boundary.InvalidInputSetsFailBit`, `Boundary.EmptyCollection` |
| нет утечек при удалении через базовый указатель | `Lifetime.NoLeakAfterDeleteThroughBasePointer`, `Lifetime.CopyIsDeepAndSourceKeepsOwnership`, `Lifetime.MoveLeavesSourceEmpty` |
