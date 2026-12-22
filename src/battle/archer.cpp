#include "battle/archer.hpp"
#include "battle/strategies.hpp"

namespace battle
{
Archer::Archer(IdType id, std::string_view name, std::int32_t hp, std::int32_t x, std::int32_t y)
    : BaseUnit(id, name, hp, x, y, 4, 2, "дальний бой", "атакует с большого расстояния")
{
    AddAbility("Оглушающая стрела", 3, std::make_unique<StunStrategy>());
}

std::string Archer::Attack() const { return m_name + " стреляет из лука"; }

std::unique_ptr<BaseUnit> Archer::Clone() const { return std::make_unique<Archer>(*this); }
}
