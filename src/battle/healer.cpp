#include "battle/healer.hpp"
#include "battle/strategies.hpp"

namespace battle
{
Healer::Healer(IdType id, std::string_view name, std::int32_t hp, std::int32_t x, std::int32_t y)
    : BaseUnit(id, name, hp, x, y, 2, 3, "поддержка", "лечит и воскрешает союзников")
{
    // Порядок важен: ИИ перебирает способности сверху вниз.
    AddAbility("Воскрешение", 4, std::make_unique<ResurrectStrategy>());
    AddAbility("Регенерация", 3, std::make_unique<RegenerationStrategy>());
}

std::string Healer::Attack() const { return m_name + " бьёт посохом"; }

std::unique_ptr<BaseUnit> Healer::Clone() const { return std::make_unique<Healer>(*this); }

void Healer::Support(BaseUnit& target) const
{
    if (!IsAlive() || !target.IsAlive())
        throw InvalidCombatAction("лечить можно только живых");
    target.Heal(15);
}

int Healer::CompareCombatants(const ICombatant& other) const
{
    return CombatAction().compare(other.CombatAction());
}
}
