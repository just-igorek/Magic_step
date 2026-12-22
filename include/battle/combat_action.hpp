#pragma once

#include "damage.hpp"

#include <string>
#include <variant>

namespace battle
{
struct PhysicalAction { Damage damage; };
struct SpellAction { Damage damage; std::string element; };
struct HealingAction { int points; };

using CombatAction = std::variant<PhysicalAction, SpellAction, HealingAction>;

template <typename... Visitors>
struct Overloaded : Visitors...
{
    using Visitors::operator()...;
};

template <typename... Visitors>
Overloaded(Visitors...) -> Overloaded<Visitors...>;
}
