#pragma once
#include "unit.hpp"

namespace battle
{
class Archer final : public BaseUnit
{
public:
    Archer(IdType id, std::string_view name, std::int32_t maxHealth = 75,
           std::int32_t x = 0, std::int32_t y = 0);
    std::string Attack() const override;
    std::string GetClassName() const override { return "Archer"; }
    std::string GetTitle() const override { return "Лучник"; }
    char Symbol() const override { return 'A'; }
    std::unique_ptr<BaseUnit> Clone() const override;

protected:
    Damage Power() const override { return Damage(20); }
};
}
