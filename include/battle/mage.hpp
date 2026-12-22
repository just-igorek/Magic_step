#pragma once
#include "unit.hpp"

namespace battle
{
class Mage final : public BaseUnit
{
public:
    Mage(IdType id, std::string_view name, std::int32_t maxHealth = 65,
         std::int32_t x = 0, std::int32_t y = 0);
    std::string Attack() const override;
    std::string GetClassName() const override { return "Mage"; }
    std::string GetTitle() const override { return "Маг"; }
    char Symbol() const override { return 'M'; }
    std::unique_ptr<BaseUnit> Clone() const override;

protected:
    Damage Power() const override { return Damage(30); }
};
}
