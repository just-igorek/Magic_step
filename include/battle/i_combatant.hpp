#pragma once

#include <string>

namespace battle
{
class BaseUnit;

class ICombatant
{
public:
    virtual ~ICombatant() noexcept = default;

    virtual std::string CombatAction() const = 0;
    virtual void Support(BaseUnit& target) const = 0;
    virtual int CompareCombatants(const ICombatant& other) const = 0;
};
}
