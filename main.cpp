#include "battle/combat_roster.hpp"
#include "battle/damage.hpp"
#include "battle/healer.hpp"
#include "battle/warrior.hpp"

#include <iostream>

using namespace battle;

int main()
{
    std::cout << "===== LAB 06: C++20 =====\n";

    Warrior warrior(20, "Sentinel", 100, 0, 0);
    Healer healer(21, "Medic", 80, 1, 0);

    // Перегрузка методов: целое число и тип-значение Damage.
    warrior.TakeDamage(5);
    warrior.TakeDamage(Damage{12});

    // Перегруженные операторы сравнения и арифметики.
    Damage light{8};
    Damage heavy{15};
    Damage combined = light + heavy;
    combined += Damage{2};
    Damage critical = combined * 2;
    critical *= 2;

    std::cout << "Damage: " << combined
              << ", critical: " << critical << '\n';
    std::cout << "Comparison: " << std::boolalpha
              << (light < heavy) << ", equal: " << (light == Damage{8})
              << ", three-way: " << (light <=> heavy < 0) << '\n';

    // Ограниченная шаблонная функция.
    std::cout << "Scaled damage: " << ScaleDamage(10, 3) << '\n';

    // Шаблонный класс принимает только реализации ICombatant.
    CombatRoster<ICombatant> roster;
    roster.Add(warrior);
    roster.Add(healer);
    roster.Sort();

    std::cout << "Combat roster (" << roster.Size() << "):\n";
    for (const ICombatant* member : roster.Members())
        std::cout << " - " << member->CombatAction() << '\n';

    std::cout << "Healer HP before support: " << healer.GetHealth() << '\n';
    healer.Support(warrior);
    std::cout << "Warrior HP after support: " << warrior.GetHealth() << '\n';

    return 0;
}
