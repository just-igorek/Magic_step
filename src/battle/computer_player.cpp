#include "battle/battle.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace battle
{
// Случайные свободные клетки в правой трети поля.
void ComputerPlayer::DeploySquad(Battle& battle)
{
    std::vector<std::pair<int, int>> cells;
    for (int y = 0; y < Battle::FieldSize; ++y)
        for (int x = Battle::FieldSize - Battle::ZoneWidth; x < Battle::FieldSize; ++x)
            cells.emplace_back(x, y);
    std::shuffle(cells.begin(), cells.end(), m_random);

    std::size_t next = 0;
    for (const auto& unit : m_squad.Units())
    {
        const auto [x, y] = cells.at(next++);
        battle.Deploy(m_squad, unit, x, y);
    }
}

void ComputerPlayer::TakeTurn(Battle& battle)
{
    m_out << "\n--- Ход компьютера ---\n";
    for (const auto& unit : m_squad.Units())
    {
        if (battle.IsFinished()) return;
        if (!unit->IsAlive()) continue;
        if (unit->IsStunned())
        {
            m_out << unit->GetName() << " оглушён и пропускает ход.\n";
            continue;
        }
        const auto act = [&]
        {
            return TryAttack(battle, *unit, true) || TryAbility(battle, *unit) ||
                   TryAttack(battle, *unit, false);
        };
        const bool acted = act();
        const BaseUnit* enemy = battle.Opponent(m_squad).NearestTo(*unit);
        if (enemy && !unit->CanReach(*enemy)) Approach(battle, *unit);
        if (!acted) act();
    }
}

// Применяет первую готовую способность к самой раненой подходящей цели.
bool ComputerPlayer::TryAbility(Battle& battle, BaseUnit& unit)
{
    const auto& abilities = unit.GetAbilities();
    for (std::size_t i = 0; i < abilities.size(); ++i)
    {
        if (!abilities[i].IsReady()) continue;
        const IAbilityStrategy& strategy = abilities[i].GetStrategy();
        BaseUnit* best = nullptr;
        for (const Squad* squad : {&battle.Opponent(m_squad), static_cast<Squad*>(&m_squad)})
            for (const auto& target : squad->Units())
                if (unit.CanReach(*target) && strategy.CanTarget(*target, squad == &m_squad) &&
                    strategy.IsUseful(*target) &&
                    (!best || target->GetHealth() < best->GetHealth()))
                    best = target.get();
        if (best)
        {
            m_out << battle.UseAbility(unit, i, *best) << '\n';
            return true;
        }
    }
    return false;
}

bool ComputerPlayer::TryAttack(Battle& battle, BaseUnit& unit, bool onlyKill)
{
    BaseUnit* best = nullptr;
    for (const auto& target : battle.Opponent(m_squad).Units())
        if (target->IsAlive() && unit.CanReach(*target) &&
            (!onlyKill || target->GetHealth() <= unit.GetPower()) &&
            (!best || target->GetHealth() < best->GetHealth()))
            best = target.get();
    if (!best) return false;
    m_out << battle.Attack(unit, *best) << '\n';
    return true;
}

// Поиск в ширину по свободным клеткам: делает первый ход кратчайшего пути к позиции,
// из которой враг достижим. Тела и юниты можно перепрыгнуть, но не занять.
void ComputerPlayer::Approach(Battle& battle, BaseUnit& unit)
{
    const BaseUnit* enemy = battle.Opponent(m_squad).NearestTo(unit);
    if (!enemy || unit.HasMoved()) return;

    constexpr int size = Battle::FieldSize;
    std::vector<std::pair<int, int>> layer{{unit.GetX(), unit.GetY()}};
    std::vector<int> first(size * size, -1); // первый ход на пути к клетке
    first[unit.GetY() * size + unit.GetX()] = unit.GetY() * size + unit.GetX();

    for (bool start = true; !layer.empty(); start = false)
    {
        std::vector<std::pair<int, int>> next;
        int goal = -1;
        int goalDistance = -1;
        for (const auto& [fromX, fromY] : layer)
            for (int y = 0; y < size; ++y)
                for (int x = 0; x < size; ++x)
                {
                    const int cell = y * size + x;
                    if (first[cell] >= 0 || !battle.Field().IsFree(x, y) ||
                        Distance(fromX, fromY, x, y) > unit.GetMoveRange())
                        continue;
                    first[cell] = start ? cell : first[fromY * size + fromX];
                    next.emplace_back(x, y);
                    // Из подходящих позиций берём самую дальнюю от врага.
                    const int distance = Distance(x, y, enemy->GetX(), enemy->GetY());
                    if (distance <= unit.GetRange() && distance > goalDistance)
                    {
                        goal = cell;
                        goalDistance = distance;
                    }
                }
        if (goal >= 0)
        {
            const int x = first[goal] % size;
            const int y = first[goal] / size;
            battle.Move(unit, x, y);
            m_out << unit.GetName() << " переходит на " << CellName(x, y) << ".\n";
            return;
        }
        layer = std::move(next);
    }
}
}
