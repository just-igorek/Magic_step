#pragma once
#include "squad.hpp"

#include <cstdint>
#include <exception>
#include <istream>
#include <ostream>
#include <random>
#include <string>

namespace battle
{
class Battle;

// Игрок вышел из программы (команда q или конец ввода).
class QuitGame : public std::exception {};

class Player
{
public:
    explicit Player(Squad& squad) : m_squad(squad) {}
    virtual ~Player() = default;
    virtual void DeploySquad(Battle& battle) = 0;
    virtual void TakeTurn(Battle& battle) = 0;

protected:
    Squad& m_squad;
};

class HumanPlayer final : public Player
{
public:
    HumanPlayer(Squad& squad, std::istream& in, std::ostream& out)
        : Player(squad), m_in(in), m_out(out) {}
    void DeploySquad(Battle& battle) override;
    void TakeTurn(Battle& battle) override;

private:
    void ControlUnit(Battle& battle, BaseUnit& unit);
    void MoveMenu(Battle& battle, BaseUnit& unit);
    void AttackMenu(Battle& battle, BaseUnit& unit);
    void AbilityMenu(Battle& battle, BaseUnit& unit);
    BaseUnit* ChooseTarget(Battle& battle, const BaseUnit& unit);
    std::string Read(const std::string& prompt);

    std::istream& m_in;
    std::ostream& m_out;
};

// Простой ИИ: полезная способность, иначе атака ближайшего или шаг к нему.
class ComputerPlayer final : public Player
{
public:
    ComputerPlayer(Squad& squad, std::ostream& out, std::uint32_t seed)
        : Player(squad), m_out(out), m_random(seed) {}
    void DeploySquad(Battle& battle) override;
    void TakeTurn(Battle& battle) override;

private:
    bool TryAbility(Battle& battle, BaseUnit& unit);
    bool TryAttack(Battle& battle, BaseUnit& unit, bool onlyKill);
    void Approach(Battle& battle, BaseUnit& unit);

    std::ostream& m_out;
    std::mt19937 m_random;
};
}
