#pragma once

#include "i_combatant.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <vector>

namespace battle
{
template <std::derived_from<ICombatant> T>
class CombatRoster
{
public:
    void Add(T& combatant) { m_combatants.push_back(&combatant); }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_combatants.size();
    }

    void Sort()
    {
        std::sort(
            m_combatants.begin(),
            m_combatants.end(),
            [](const T* left, const T* right)
            {
                return left->CompareCombatants(*right) < 0;
            });
    }

    [[nodiscard]] const std::vector<T*>& Members() const noexcept
    {
        return m_combatants;
    }

private:
    std::vector<T*> m_combatants;
};

template <std::integral T>
[[nodiscard]] constexpr int ScaleDamage(int baseDamage, T multiplier)
{
    return baseDamage * static_cast<int>(multiplier);
}
}
