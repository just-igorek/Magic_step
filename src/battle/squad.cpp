#include "battle/squad.hpp"
#include "battle/archer.hpp"
#include "battle/healer.hpp"
#include "battle/mage.hpp"
#include "battle/warrior.hpp"

#include <algorithm>

namespace battle
{
bool Squad::Add(std::shared_ptr<BaseUnit> unit)
{
    if (!unit || IsComplete()) return false;
    for (const auto& member : m_units)
        if (member->GetClassName() == unit->GetClassName()) return false;
    unit->SetEnemySide(m_enemySide);
    m_units.push_back(std::move(unit));
    return true;
}

bool Squad::Contains(const BaseUnit& unit) const
{
    return std::ranges::any_of(m_units, [&](const auto& u) { return u.get() == &unit; });
}

bool Squad::IsDefeated() const { return AliveCount() == 0; }

BaseUnit* Squad::NearestTo(const BaseUnit& unit) const
{
    BaseUnit* best = nullptr;
    int bestDistance = 0;
    for (const auto& candidate : m_units)
    {
        if (!candidate->IsAlive()) continue;
        const int distance = Distance(unit.GetX(), unit.GetY(), candidate->GetX(), candidate->GetY());
        // При равенстве добиваем самого раненого.
        if (!best || distance < bestDistance ||
            (distance == bestDistance && candidate->GetHealth() < best->GetHealth()))
        {
            best = candidate.get();
            bestDistance = distance;
        }
    }
    return best;
}

void Squad::StartRound() { for (const auto& unit : m_units) unit->StartRound(); }

void Squad::EndTurn(TickMoment moment) { for (const auto& unit : m_units) unit->EndTurn(moment); }

std::size_t Squad::AliveCount() const
{
    return static_cast<std::size_t>(
        std::ranges::count_if(m_units, [](const auto& u) { return u->IsAlive(); }));
}

int Squad::DamageTaken() const
{
    int total = 0;
    for (const auto& unit : m_units) total += unit->GetDamageTaken();
    return total;
}

Squad MakeSquad(bool enemySide)
{
    Squad squad(enemySide);
    const BaseUnit::IdType base = enemySide ? 5 : 1;
    const std::string prefix = enemySide ? "Вражеский " : "";
    squad.Add(std::make_shared<Warrior>(base, prefix + (enemySide ? "воин" : "Воин")));
    squad.Add(std::make_shared<Archer>(base + 1, prefix + (enemySide ? "лучник" : "Лучник")));
    squad.Add(std::make_shared<Mage>(base + 2, prefix + (enemySide ? "маг" : "Маг")));
    squad.Add(std::make_shared<Healer>(base + 3, prefix + (enemySide ? "медик" : "Медик")));
    return squad;
}
}
