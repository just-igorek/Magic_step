#include "battle/warrior.hpp"
#include "battle/strategies.hpp"

namespace battle
{
Warrior::Warrior(IdType id, std::string_view name, std::int32_t hp, std::int32_t x, std::int32_t y)
    : BaseUnit(id, name, hp, x, y, 1, 3, "ближний бой", "крепкий боец передовой")
{
    AddAbility("Щит", 3, std::make_unique<ShieldStrategy>());
}

std::string Warrior::Attack() const { return m_name + " бьёт мечом"; }

std::unique_ptr<BaseUnit> Warrior::Clone() const { return std::make_unique<Warrior>(*this); }

void Warrior::Support(BaseUnit& target) const
{
    if (!IsAlive() || !target.IsAlive())
        throw InvalidCombatAction("поддержка возможна только между живыми юнитами");
    target.Heal(5);
}

int Warrior::CompareCombatants(const ICombatant& other) const
{
    return CombatAction().compare(other.CombatAction());
}
}
