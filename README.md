# Magic Step — лабораторная работа на C#

C#-версия проекта использует .NET 8. Исходный код расположен в каталоге `csharp/`.

## Основные сущности

- `BaseUnit.cs` — абстрактный базовый класс боевой единицы.
- `Warrior.cs`, `Archer.cs`, `Mage.cs`, `Healer.cs` — игровые классы юнитов.
- `ICombatant.cs`, `IAbilityStrategy.cs` — интерфейсы в отдельных файлах.
- `Damage.cs` — тип-значение для величины урона с перегруженными операторами.
- `CombatRoster<T>` — обобщённая коллекция бойцов с ограничением `ICombatant`.
- `CombatMath.cs` — обобщённый числовой метод с ограничением `INumber<T>`.
- `Cell.cs`, `Battlefield.cs`, `BattleLog.cs` — игровые сущности предыдущих работ.

## Лабораторная работа 6

- Перегрузка `BaseUnit.TakeDamage` для `int` и `Damage`.
- Для `Damage` реализованы арифметические операторы, сравнение, `Equals` и `GetHashCode`.
- `CombatMath.Scale<T>` использует ограничение `INumber<T>`.
- `CombatRoster<T>` использует ограничение интерфейсом `ICombatant`.

## Сборка и запуск

Нужен .NET SDK 8.0 или новее. Из корня репозитория:

```bash
dotnet build csharp
dotnet run --project csharp
```
