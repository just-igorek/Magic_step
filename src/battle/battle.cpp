#include "battle/battle.hpp"

#include <sstream>

namespace battle
{
std::string CellName(int x, int y)
{
    return std::string(1, static_cast<char>('A' + x)) + std::to_string(y + 1);
}

Battle::Battle(std::istream& in, std::ostream& out, std::uint32_t seed)
    : m_squads{MakeSquad(false), MakeSquad(true)}, m_out(out)
{
    m_players[0] = std::make_unique<HumanPlayer>(m_squads[0], in, out);
    m_players[1] = std::make_unique<ComputerPlayer>(m_squads[1], out, seed);
}

// Левая треть поля — игрок, правая — компьютер.
bool Battle::Deploy(Squad& squad, const std::shared_ptr<BaseUnit>& unit, int x, int y)
{
    if (!unit || !squad.Contains(*unit)) return false;
    if (m_field.IsValidPosition(unit->GetX(), unit->GetY()) &&
        m_field.GetCell(unit->GetX(), unit->GetY()).GetUnit() == unit)
        return false; // уже стоит на поле
    const bool enemy = &squad == &m_squads[1];
    const bool inZone = enemy ? x >= FieldSize - ZoneWidth : x < ZoneWidth;
    return inZone && m_field.PlaceUnit(unit, x, y);
}

void Battle::DeploySquads()
{
    for (auto& player : m_players) player->DeploySquad(*this);
}

void Battle::PlayRound()
{
    ++m_round;
    m_out << "\n========== Раунд " << m_round << " ==========\n";
    for (auto& squad : m_squads) squad.StartRound(); // эффекты и перезарядки
    for (int side = 0; side < 2 && !IsFinished(); ++side)
        PlayTurn(*m_players[side], m_squads[side]);
}

void Battle::PlayTurn(Player& player, Squad& squad)
{
    player.TakeTurn(*this);
    squad.EndTurn(TickMoment::OwnTurnEnd);
    Opponent(squad).EndTurn(TickMoment::EnemyTurnEnd);
}

void Battle::Move(BaseUnit& unit, int x, int y)
{
    if (!unit.IsAlive()) throw InvalidCombatAction("погибший юнит не может ходить");
    if (unit.IsStunned()) throw InvalidCombatAction("юнит оглушён");
    if (unit.HasMoved()) throw InvalidCombatAction("этот юнит уже перемещался в этом раунде");
    if (!m_field.IsValidPosition(x, y)) throw InvalidCombatAction("клетка вне поля");
    if (!m_field.IsFree(x, y)) throw InvalidCombatAction("клетка занята");
    if (!unit.CanMove(x, y))
        throw InvalidCombatAction("слишком далеко: дальность хода " +
                                  std::to_string(unit.GetMoveRange()));
    if (!m_field.MoveUnit(unit, x, y)) throw InvalidCombatAction("переместиться не удалось");
}

namespace
{
void RequireAction(const BaseUnit& unit)
{
    if (!unit.IsAlive()) throw InvalidCombatAction("погибший юнит не может действовать");
    if (unit.IsStunned()) throw InvalidCombatAction("юнит оглушён");
    if (unit.HasActed()) throw InvalidCombatAction("этот юнит уже действовал в этом раунде");
}
}

std::string Battle::Attack(BaseUnit& unit, BaseUnit& target)
{
    RequireAction(unit);
    if (!target.IsAlive()) throw InvalidCombatAction("нельзя атаковать погибшего");
    if (SquadOf(unit).Contains(target)) throw InvalidCombatAction("нельзя атаковать союзника");
    if (!unit.CanReach(target)) throw InvalidCombatAction("цель вне радиуса");
    return unit.Strike(target);
}

std::string Battle::UseAbility(BaseUnit& unit, std::size_t index, BaseUnit& target)
{
    RequireAction(unit);
    if (!unit.CanReach(target)) throw InvalidCombatAction("цель вне радиуса");
    return unit.UseAbility(index, target, SquadOf(unit).Contains(target));
}

void Battle::Skip(BaseUnit& unit) { unit.Skip(); }

Squad& Battle::Opponent(const Squad& squad)
{
    return &squad == &m_squads[0] ? m_squads[1] : m_squads[0];
}

Squad& Battle::SquadOf(const BaseUnit& unit)
{
    return m_squads[0].Contains(unit) ? m_squads[0] : m_squads[1];
}

bool Battle::IsFinished() const { return m_squads[0].IsDefeated() || m_squads[1].IsDefeated(); }

const Squad* Battle::Winner() const
{
    const bool first = m_squads[0].IsDefeated();
    const bool second = m_squads[1].IsDefeated();
    if (first == second) return nullptr;
    return first ? &m_squads[1] : &m_squads[0];
}

std::string Battle::Summary() const
{
    std::ostringstream out;
    const Squad* winner = Winner();
    if (winner) out << (winner == &m_squads[0] ? "Победа! Отряд игрока победил."
                                               : "Поражение. Победил компьютер.");
    else out << (IsFinished() ? "Ничья: оба отряда погибли." : "Бой не окончен.");
    out << "\nРаундов: " << m_round
        << "\nОтряд игрока: в живых " << m_squads[0].AliveCount()
        << ", получено урона " << m_squads[0].DamageTaken()
        << "\nОтряд компьютера: в живых " << m_squads[1].AliveCount()
        << ", получено урона " << m_squads[1].DamageTaken() << '\n';
    return out.str();
}

void Battle::Print(std::ostream& out) const
{
    out << '\n';
    m_field.Print(out);
    out << "Заглавные — ваши, строчные — противника, x — тело. "
           "W воин, A лучник, M маг, H медик.\n";
    for (const auto& squad : m_squads)
    {
        out << (&squad == &m_squads[0] ? "Ваш отряд:\n" : "Противник:\n");
        for (const auto& unit : squad.Units())
        {
            out << "  " << unit->Symbol() << ' ' << unit->GetTitle() << ' '
                << CellName(unit->GetX(), unit->GetY()) << "  HP " << unit->GetHealth() << '/'
                << unit->GetMaxHealth();
            if (!unit->IsAlive())
                out << (unit->CanRevive() ? "  погиб (можно воскресить)" : "  погиб");
            for (const auto& effect : unit->GetEffects())
                out << "  [" << effect->Name() << ' ' << effect->GetDuration() << ']';
            out << '\n';
        }
    }
}
}
