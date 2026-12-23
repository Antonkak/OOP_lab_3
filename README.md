# Лабораторная работа 3 — вариант 14: `GeoCoordinate` и `GeoCoordinateSet`

## Вариант и требования

- **Вариант 14:** `GeoCoordinate` — широта/долгота.
- **Представление:** отсортированный динамический массив (`GeoCoordinate* data_`, `size_`, `capacity_`).
- **Порядок:** лексикографический — сначала по `latitude_`, затем по `longitude_`.
- **Операции:** бинарный поиск (`contains`, `operator()`), вставка со сдвигом (`add`, `+=`), удаление со сдвигом (`remove`, `-=`), рост `capacity_` удвоением, объединение `|`, пересечение `&`, разность `-`, проверка подмножества `<=` за линейное время через двухпутевое слияние, `==`, `!=`, потоковый вывод `<<`.
- **Ограничения:** без шаблонов (`template`), без контейнеров STL (`std::vector`, `std::set` и др.), без `std::string` и умных указателей — ручное управление памятью `new[]`/`delete[]`, правило пяти, `copy-and-swap`.

## Структура проекта

```
lab_3/
├── CMakeLists.txt
├── main.cpp
├── README.md
├── src/
│   ├── geo_coordinate.h
│   ├── geo_coordinate.cpp
│   ├── geo_coordinate_set.h
│   └── geo_coordinate_set.cpp
└── tests/
    └── test_geo_coordinate_set.cpp
```

## Сложность операций

| Операция | Сложность | Примечание |
|---|---|---|
| `contains`, `operator()` | $O(\log n)$ | Бинарный поиск (`lowerBound`) |
| `add`, `remove` | $O(n)$ | Бинарный поиск $O(\log n)$ + сдвиг вправо/влево $O(n)$, рост ёмкости $2\times$ |
| `|`, `&`, `-`, `<=`, `==`, `!=` | $O(n + m)$ | Двухпутевое слияние отсортированных массивов |
| Перемещение (`&&`) и `swap` | $O(1)$ | `noexcept` обмен указателей и размеров |

## Сборка и запуск

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build
./build/lab03_main
ctest --test-dir build --output-on-failure
```

С санитайзером:

```sh
cmake -S . -B build-asan -DENABLE_ASAN=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```
