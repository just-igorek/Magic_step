#pragma once
#include "i_combatant.hpp"
#include "unit.hpp"

namespace battle
{
class Warrior final : public BaseUnit, public ICombatant
{
public:
    Warrior(IdType id, std::string_view name, std::int32_t maxHealth = 100,
            std::int32_t x = 0, std::int32_t y = 0);
    std::string Attack() const override;
    std::string GetClassName() const override { return "Warrior"; }
    std::string GetTitle() const override { return "Воин"; }
    char Symbol() const override { return 'W'; }
    std::unique_ptr<BaseUnit> Clone() const override;
    std::string CombatAction() const override { return Attack(); }
    void Support(BaseUnit& target) const override;
    int CompareCombatants(const ICombatant& other) const override;

protected:
    Damage Power() const override { return Damage(25); }
};
}
