#pragma once
#include "battlefield.hpp"
#include "player.hpp"
#include "squad.hpp"

#include <array>
#include <memory>
#include <ostream>
#include <random>
#include <string>

namespace battle
{
// Контроллер боя: владеет полем, отрядами и сторонами, проверяет правила.
class Battle
{
public:
    static constexpr int FieldSize = 9;
    static constexpr int ZoneWidth = FieldSize / 3; // треть поля для расстановки

    Battle(std::istream& in, std::ostream& out, std::uint32_t seed);

    bool Deploy(Squad& squad, const std::shared_ptr<BaseUnit>& unit, int x, int y);
    void DeploySquads();
    void PlayRound();
    void Move(BaseUnit& unit, int x, int y);
    std::string Attack(BaseUnit& unit, BaseUnit& target);
    std::string UseAbility(BaseUnit& unit, std::size_t index, BaseUnit& target);
    void Skip(BaseUnit& unit);

    Squad& Opponent(const Squad& squad);
    Squad& PlayerSquad() { return m_squads[0]; }
    Squad& EnemySquad() { return m_squads[1]; }
    const Battlefield& Field() const { return m_field; }
    int Round() const { return m_round; }
    bool IsFinished() const;
    const Squad* Winner() const; // nullptr — победителя нет
    std::string Summary() const;
    void Print(std::ostream& out) const;

private:
    Squad& SquadOf(const BaseUnit& unit);
    void PlayTurn(Player& player, Squad& squad);

    Battlefield m_field{FieldSize, FieldSize};
    std::array<Squad, 2> m_squads;
    std::array<std::unique_ptr<Player>, 2> m_players;
    std::ostream& m_out;
    int m_round{0};
};

std::string CellName(int x, int y); // (0, 0) -> "A1"
}
