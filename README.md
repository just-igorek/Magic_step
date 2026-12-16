# Magic Step — лабораторная работа на C++20

Игровой проект с боевыми классами. Заголовки находятся в `include/battle/`, реализации — в `src/battle/`, демонстрация ЛР 7 — в `main.cpp`.

## Основные сущности

- `BaseUnit` — абстрактный базовый класс боевой единицы.
- `Warrior`, `Archer`, `Mage`, `Healer` — производные игровые классы.
- `Damage` — тип-значение величины урона.
- `UnitCollection` — коллекция, владеющая юнитами через `std::unique_ptr<BaseUnit>`.
- `FineCalculator` — объект, хранящий заменяемую политику расчёта в `std::function`.

## Лабораторная работа 7

- Контейнеры: `std::array`, `std::vector`, `std::list`, `std::map`, `std::span`.
- Полиморфное хранение производных классов в `std::vector<std::unique_ptr<BaseUnit>>`.
- Алгоритмы `min_element`, `max_element`, `find`, `find_if`, `copy`, `copy_if`, `erase_if`, `sort`, `transform`, `any_of`.
- Ленивые представления `std::views::filter` и `std::views::transform`.
- `std::variant` и `std::visit` для физических атак, заклинаний и лечения.
- Лямбды с захватом по значению, по ссылке и `[this]`.
- `std::function` для сменяемой политики расчёта штрафа.
- Обобщённая лямбда для обхода контейнеров разных типов.

## Сборка и запуск

Нужен компилятор с поддержкой C++20.

### Windows (MinGW-w64 / g++), PowerShell

Из корня репозитория:

```powershell
g++ -std=c++20 -Wall -Wextra -pedantic -Iinclude main.cpp src/battle/archer.cpp src/battle/battlefield.cpp src/battle/cell.cpp src/battle/healer.cpp src/battle/mage.cpp src/battle/unit.cpp src/battle/warrior.cpp -o battle.exe
./battle.exe
```

### Linux / macOS (GCC или Clang)

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -pedantic -Iinclude main.cpp src/battle/*.cpp -o build/battle
./build/battle
```

В реализации ЛР 7 используются `std::views`, поэтому необходима полноценная поддержка C++20 ranges.
