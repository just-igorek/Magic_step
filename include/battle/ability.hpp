#pragma once

#include "i_ability_strategy.hpp"

#include <memory>
#include <string>

namespace battle
{
class Ability
{
public:
    Ability(std::string name, int cooldown, std::unique_ptr<IAbilityStrategy> strategy);
    Ability(const Ability& other);
    Ability(Ability&&) noexcept = default;

    bool IsReady() const { return m_remaining == 0; }
    std::string Use(BaseUnit& user, BaseUnit& target, bool isAlly);
    void Tick() { if (m_remaining > 0) --m_remaining; }

    const std::string& GetName() const { return m_name; }
    int GetRemaining() const { return m_remaining; }
    const IAbilityStrategy& GetStrategy() const { return *m_strategy; }

private:
    std::string m_name;
    int m_cooldown;
    int m_remaining{0};
    std::unique_ptr<IAbilityStrategy> m_strategy;
};
}
