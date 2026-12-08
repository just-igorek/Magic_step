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

### VS Code IntelliSense

Если редактор подчёркивает `std::derived_from`, `std::integral`, `<=>`, `<` или `==` в `Damage`, проверьте, что стандарт языка для C++ установлен в **C++20**. В локальном файле `.vscode/c_cpp_properties.json` укажите:

```json
{
  "configurations": [
    {
      "name": "Win32",
      "includePath": ["${workspaceFolder}/**"],
      "cppStandard": "c++20",
      "cStandard": "c17"
    }
  ],
  "version": 4
}
```

После изменения выполните команду **C/C++: Reset IntelliSense Database** через палитру команд VS Code.
