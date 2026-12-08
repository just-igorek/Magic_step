# Magic Step — лабораторная работа на C++20

C++-версия проекта. Заголовки находятся в `include/battle/`, реализации — в `src/battle/`, точка входа — `main.cpp`.

## Основные сущности

- `BaseUnit` — абстрактная базовая боевая единица.
- `Warrior`, `Archer`, `Mage`, `Healer` — игровые классы юнитов.
- `ICombatant`, `IAbilityStrategy` — интерфейсы в отдельных именных заголовках.
- `Damage` — тип-значение для величины урона с перегруженными операторами.
- `CombatRoster<T>` — шаблонный список бойцов, ограниченный концептом `std::derived_from<ICombatant>`.
- `Cell`, `Battlefield`, `UnitProfile` — остальные игровые сущности предыдущих работ.

## Лабораторная работа 6

- Перегрузка `BaseUnit::TakeDamage` для `int` и `Damage`.
- Для `Damage` перегружены сравнение (`==`, `<=>`), арифметика (`+`, `-`, `*`), составные операции (`+=`, `*=`) и вывод через `operator<<`.
- `ScaleDamage` — шаблонная функция с ограничением `std::integral`.
- `CombatRoster<T>` — шаблонный класс с ограничением `std::derived_from<ICombatant>`.

## Сборка и запуск

Нужен GCC или Clang с поддержкой C++20. Из корня репозитория:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -pedantic -Iinclude main.cpp src/battle/*.cpp -o build/battle
./build/battle
```
