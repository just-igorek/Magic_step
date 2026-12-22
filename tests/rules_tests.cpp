#include "battle/battle.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>

using namespace battle;

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";  \
            std::exit(1);                                                   \
        }                                                                   \
    } while (false)

#define CHECK_REFUSED(expression)                                           \
    do {                                                                    \
        bool refused = false;                                               \
        try { expression; } catch (const InvalidCombatAction&) { refused = true; } \
        CHECK(refused);                                                     \
    } while (false)

namespace
{
enum { W, A, M, H };

BaseUnit& Unit(Squad& squad, int index) { return *squad.Units()[index]; }

void Place(Battle& battle)
{
    for (int i = 0; i < 4; ++i)
    {
        CHECK(battle.Deploy(battle.PlayerSquad(), battle.PlayerSquad().Units()[i], 2, i * 2));
        CHECK(battle.Deploy(battle.EnemySquad(), battle.EnemySquad().Units()[i], 6, i * 2));
    }
}

void Deployment()
{
    std::istringstream in;
    std::ostringstream out;
    Battle battle(in, out, 1);
    auto& mine = battle.PlayerSquad();
    CHECK(!battle.Deploy(mine, mine.Units()[W], 3, 0));  // не своя треть
    CHECK(!battle.Deploy(mine, mine.Units()[W], 0, 9));  // вне поля
    CHECK(battle.Deploy(mine, mine.Units()[W], 0, 0));
    CHECK(!battle.Deploy(mine, mine.Units()[A], 0, 0));  // занято

    for (std::uint32_t seed = 0; seed < 200; ++seed)
    {
        Battle random(in, out, seed);
        ComputerPlayer computer(random.EnemySquad(), out, seed);
        computer.DeploySquad(random);
        for (const auto& unit : random.EnemySquad().Units())
        {
            CHECK(unit->GetX() >= 6 && unit->GetX() <= 8);
            CHECK(random.Field().GetCell(unit->GetX(), unit->GetY()).GetUnit() == unit);
        }
    }
}

void Rules()
{
    std::istringstream in;
    std::ostringstream out;
    Battle battle(in, out, 1);
    Place(battle);
    auto& mine = battle.PlayerSquad();
    auto& enemy = battle.EnemySquad();
    mine.StartRound();
    enemy.StartRound();

    CHECK_REFUSED(battle.Attack(Unit(mine, W), Unit(enemy, W)));   // вне радиуса
    CHECK(!Unit(mine, W).HasActed());                             // действие не потрачено
    CHECK_REFUSED(battle.Move(Unit(mine, W), 6, 0));              // занято
    CHECK_REFUSED(battle.Move(Unit(mine, W), -1, 0));             // вне поля
    CHECK_REFUSED(battle.Move(Unit(mine, W), 2, 5));              // дальше хода
    battle.Move(Unit(mine, W), 5, 0);
    CHECK_REFUSED(battle.Move(Unit(mine, W), 4, 0));              // второе перемещение
    battle.Attack(Unit(mine, W), Unit(enemy, W));
    CHECK(Unit(enemy, W).GetHealth() == 75);
    CHECK_REFUSED(battle.Attack(Unit(mine, W), Unit(enemy, W)));  // второе действие
}

void Effects()
{
    std::istringstream in;
    std::ostringstream out;
    Battle battle(in, out, 1);
    Place(battle);
    auto& mine = battle.PlayerSquad();
    auto& enemy = battle.EnemySquad();

    BaseUnit& victim = Unit(enemy, A);
    victim.AddEffect(std::make_unique<Poison>());
    for (int round = 0; round < 4; ++round) victim.StartRound();
    CHECK(victim.GetHealth() == 45);  // ровно три срабатывания
    CHECK(victim.GetEffects().empty());

    victim.AddEffect(std::make_unique<Stun>());
    CHECK(!victim.CanAct());
    victim.EndTurn(TickMoment::EnemyTurnEnd);
    CHECK(victim.IsStunned());
    victim.EndTurn(TickMoment::OwnTurnEnd);
    CHECK(!victim.IsStunned());

    BaseUnit& tank = Unit(mine, W);
    tank.AddEffect(std::make_unique<Shield>());
    tank.TakeDamage(25);
    CHECK(tank.GetHealth() == 85);

    const auto copy = Unit(mine, H).Clone();
    CHECK(copy->GetAbilities().size() == 2);
}

void Resurrection()
{
    std::istringstream in;
    std::ostringstream out;
    Battle battle(in, out, 1);
    Place(battle);
    auto& mine = battle.PlayerSquad();
    BaseUnit& healer = Unit(mine, H);
    BaseUnit& mage = Unit(mine, M);

    CHECK_REFUSED(battle.UseAbility(healer, 0, mage));  // живой
    mage.LoseHealth(1000);
    CHECK(mage.GetHealth() == 0 && !mage.IsAlive());
    CHECK_REFUSED(battle.UseAbility(healer, 1, mage));  // лечить погибшего
    battle.UseAbility(healer, 0, mage);
    CHECK(mage.IsAlive() && mage.GetHealth() == 32 && !mage.CanAct());
    mage.StartRound();
    CHECK(mage.CanAct());
    healer.StartRound();
    CHECK_REFUSED(battle.UseAbility(healer, 0, mage));  // перезарядка

    mage.LoseHealth(1000);
    for (int round = 0; round < 3; ++round) mage.StartRound();
    CHECK(mage.CanRevive());
    mage.StartRound();
    CHECK(!mage.CanRevive());
}

// Два ИИ играют друг против друга: каждая партия должна заканчиваться.
void SelfPlay()
{
    std::istringstream in;
    for (std::uint32_t seed = 0; seed < 5000; ++seed)
    {
        std::ostringstream out;
        Battle battle(in, out, seed);
        ComputerPlayer first(battle.PlayerSquad(), out, seed);
        ComputerPlayer second(battle.EnemySquad(), out, seed + 1000);
        for (int i = 0; i < 4; ++i)
            CHECK(battle.Deploy(battle.PlayerSquad(), battle.PlayerSquad().Units()[i], 1, i * 2));
        second.DeploySquad(battle);
        int round = 0;
        while (!battle.IsFinished() && round++ < 200)
        {
            battle.PlayerSquad().StartRound();
            battle.EnemySquad().StartRound();
            for (ComputerPlayer* player : {&first, &second})
            {
                if (battle.IsFinished()) break;
                player->TakeTurn(battle);
                Squad& own = player == &first ? battle.PlayerSquad() : battle.EnemySquad();
                own.EndTurn(TickMoment::OwnTurnEnd);
                battle.Opponent(own).EndTurn(TickMoment::EnemyTurnEnd);
            }
        }
        if (!battle.IsFinished()) std::cerr << "seed " << seed << " did not finish\n";
        CHECK(battle.IsFinished());
    }
}
}

int main()
{
    Deployment();
    Rules();
    Effects();
    Resurrection();
    SelfPlay();
    std::cout << "All rule tests passed\n";
}
