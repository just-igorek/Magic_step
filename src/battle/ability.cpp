#include "battle/ability.hpp"
#include "battle/errors.hpp"

#include <utility>

namespace battle
{
Ability::Ability(std::string name, int cooldown, std::unique_ptr<IAbilityStrategy> strategy)
    : m_name(std::move(name)), m_cooldown(cooldown), m_strategy(std::move(strategy)) {}

Ability::Ability(const Ability& other)
    : m_name(other.m_name), m_cooldown(other.m_cooldown), m_remaining(other.m_remaining),
      m_strategy(other.m_strategy->Clone()) {}

std::string Ability::Use(BaseUnit& user, BaseUnit& target, bool isAlly)
{
    if (!IsReady())
        throw InvalidCombatAction("способность на перезарядке (раундов: " +
                                  std::to_string(m_remaining) + ")");
    if (!m_strategy->CanTarget(target, isAlly))
        throw InvalidCombatAction("эта цель не подходит для способности");
    std::string result = m_strategy->Apply(user, target);
    m_remaining = m_cooldown;
    return result;
}
}
