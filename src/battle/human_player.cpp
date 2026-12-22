#include "battle/battle.hpp"

#include <cctype>
#include <optional>
#include <utility>
#include <vector>

namespace battle
{
namespace
{
// Разбирает клетку вида "B3"; без проверки границ поля.
std::optional<std::pair<int, int>> ParseCell(const std::string& text)
{
    if (text.size() < 2 || text.size() > 3 || !std::isalpha(static_cast<unsigned char>(text[0])))
        return std::nullopt;
    int row = 0;
    for (std::size_t i = 1; i < text.size(); ++i)
    {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) return std::nullopt;
        row = row * 10 + (text[i] - '0');
    }
    return std::pair{std::toupper(static_cast<unsigned char>(text[0])) - 'A', row - 1};
}

std::optional<std::size_t> ParseIndex(const std::string& text, std::size_t count)
{
    for (std::size_t i = 0; i < count; ++i)
        if (text == std::to_string(i + 1)) return i;
    return std::nullopt;
}

bool HasOptions(const BaseUnit& unit)
{
    return unit.IsAlive() && !unit.IsStunned() && !(unit.HasMoved() && unit.HasActed());
}
}

std::string HumanPlayer::Read(const std::string& prompt)
{
    m_out << prompt << std::flush;
    std::string line;
    if (!std::getline(m_in, line)) throw QuitGame{};
    std::string word;
    for (const char c : line)
        if (!std::isspace(static_cast<unsigned char>(c))) word += c;
    if (word == "q" || word == "Q") throw QuitGame{};
    return word;
}

void HumanPlayer::DeploySquad(Battle& battle)
{
    m_out << "\nРасставьте отряд в левой трети поля: столбцы A–C, строки 1–9 (q — выход).\n";
    for (const auto& unit : m_squad.Units())
    {
        while (true)
        {
            battle.Field().Print(m_out);
            const auto cell = ParseCell(Read("Клетка для юнита «" + unit->GetTitle() + "»: "));
            if (!cell) { m_out << "Введите клетку, например B3.\n"; continue; }
            const auto [x, y] = *cell;
            if (!battle.Field().IsValidPosition(x, y)) m_out << "Нельзя: клетка вне поля.\n";
            else if (x >= Battle::ZoneWidth) m_out << "Нельзя: это не ваша треть поля.\n";
            else if (!battle.Deploy(m_squad, unit, x, y)) m_out << "Нельзя: клетка занята.\n";
            else break;
        }
    }
}

void HumanPlayer::TakeTurn(Battle& battle)
{
    m_out << "\n--- Ваш ход ---\n";
    while (!battle.IsFinished())
    {
        bool anyLeft = false;
        for (const auto& unit : m_squad.Units()) anyLeft = anyLeft || HasOptions(*unit);
        if (!anyLeft) return;

        battle.Print(m_out);
        const auto& units = m_squad.Units();
        for (std::size_t i = 0; i < units.size(); ++i)
        {
            const BaseUnit& unit = *units[i];
            m_out << i + 1 << ") " << unit.GetTitle();
            if (!unit.IsAlive()) m_out << " — погиб";
            else if (unit.IsStunned()) m_out << " — оглушён";
            else if (!HasOptions(unit)) m_out << " — ход сделан";
            else if (unit.HasMoved()) m_out << " — уже перемещался";
            else if (unit.HasActed()) m_out << " — уже действовал";
            m_out << '\n';
        }
        const std::string input = Read("Юнит (1-4), e — закончить ход, q — выход: ");
        if (input == "e" || input == "E") return;
        const auto index = ParseIndex(input, units.size());
        if (!index) { m_out << "Неизвестная команда.\n"; continue; }
        BaseUnit& unit = *units[*index];
        if (!unit.IsAlive()) m_out << "Нельзя: юнит погиб.\n";
        else if (unit.IsStunned()) m_out << "Нельзя: юнит оглушён.\n";
        else if (!HasOptions(unit)) m_out << "Нельзя: этот юнит уже действовал в этом раунде.\n";
        else ControlUnit(battle, unit);
    }
}

void HumanPlayer::ControlUnit(Battle& battle, BaseUnit& unit)
{
    while (HasOptions(unit) && !battle.IsFinished())
    {
        m_out << '\n' << unit.GetTitle() << " на " << CellName(unit.GetX(), unit.GetY())
              << " (ход " << unit.GetMoveRange() << ", радиус " << unit.GetRange() << ")\n";
        const std::string input = Read(
            "1 переместиться, 2 атаковать, 3 способность, 4 пропустить, "
            "i сведения, 0 назад: ");
        try
        {
            if (input == "0") return;
            if (input == "1") MoveMenu(battle, unit);
            else if (input == "2") AttackMenu(battle, unit);
            else if (input == "3") AbilityMenu(battle, unit);
            else if (input == "4") { battle.Skip(unit); return; }
            else if (input == "i")
            {
                m_out << unit.Describe() << '\n';
                for (const auto& ability : unit.GetAbilities())
                    m_out << "  " << ability.GetName() << ": перезарядка "
                          << ability.GetRemaining() << '\n';
            }
            else m_out << "Неизвестная команда.\n";
        }
        catch (const InvalidCombatAction& error)
        {
            m_out << "Нельзя: " << error.what() << ".\n";
        }
    }
}

void HumanPlayer::MoveMenu(Battle& battle, BaseUnit& unit)
{
    if (unit.HasMoved())
        throw InvalidCombatAction("этот юнит уже перемещался в этом раунде");
    const std::string input = Read("Куда (например D5), 0 — назад: ");
    if (input == "0") return;
    const auto cell = ParseCell(input);
    if (!cell) { m_out << "Введите клетку, например D5.\n"; return; }
    battle.Move(unit, cell->first, cell->second);
    battle.Print(m_out);
}

BaseUnit* HumanPlayer::ChooseTarget(Battle& battle, const BaseUnit& unit)
{
    std::vector<BaseUnit*> targets;
    for (const Squad* squad : {&battle.Opponent(m_squad), static_cast<Squad*>(&m_squad)})
        for (const auto& target : squad->Units())
        {
            targets.push_back(target.get());
            m_out << targets.size() << ") " << (squad == &m_squad ? "свой " : "враг ")
                  << target->GetTitle() << ' ' << CellName(target->GetX(), target->GetY())
                  << ", HP " << target->GetHealth() << ", расстояние "
                  << Distance(unit.GetX(), unit.GetY(), target->GetX(), target->GetY())
                  << (unit.CanReach(*target) ? "" : " (вне радиуса)")
                  << (target->IsAlive() ? "" : " (тело)") << '\n';
        }
    const auto index = ParseIndex(Read("Цель (номер), 0 — назад: "), targets.size());
    return index ? targets[*index] : nullptr;
}

void HumanPlayer::AttackMenu(Battle& battle, BaseUnit& unit)
{
    if (unit.HasActed()) throw InvalidCombatAction("этот юнит уже действовал в этом раунде");
    if (BaseUnit* target = ChooseTarget(battle, unit))
        m_out << battle.Attack(unit, *target) << '\n';
}

void HumanPlayer::AbilityMenu(Battle& battle, BaseUnit& unit)
{
    if (unit.HasActed()) throw InvalidCombatAction("этот юнит уже действовал в этом раунде");
    const auto& abilities = unit.GetAbilities();
    for (std::size_t i = 0; i < abilities.size(); ++i)
    {
        m_out << i + 1 << ") " << abilities[i].GetName();
        if (!abilities[i].IsReady())
            m_out << " (перезарядка: " << abilities[i].GetRemaining() << ')';
        m_out << '\n';
    }
    const auto index = ParseIndex(Read("Способность (номер), 0 — назад: "), abilities.size());
    if (!index) return;
    if (!abilities[*index].IsReady()) throw InvalidCombatAction("способность на перезарядке");
    if (BaseUnit* target = ChooseTarget(battle, unit))
        m_out << battle.UseAbility(unit, *index, *target) << '\n';
}
}
