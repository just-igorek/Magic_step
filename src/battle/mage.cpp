#include "battle/mage.hpp"
#include "battle/strategies.hpp"

namespace battle
{
Mage::Mage(IdType id, std::string_view name, std::int32_t hp, std::int32_t x, std::int32_t y)
    : BaseUnit(id, name, hp, x, y, 3, 2, "магия", "наносит большой урон стихией")
{
    AddAbility("Яд", 3, std::make_unique<PoisonStrategy>());
}

std::string Mage::Attack() const { return m_name + " бросает огненный шар"; }

std::unique_ptr<BaseUnit> Mage::Clone() const { return std::make_unique<Mage>(*this); }
}
