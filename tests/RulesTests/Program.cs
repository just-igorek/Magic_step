using System.Runtime.CompilerServices;
using MagicStep;

const int W = 0, A = 1, M = 2, H = 3;

static void Check(bool condition, [CallerArgumentExpression(nameof(condition))] string text = "")
{
    if (!condition) throw new Exception($"FAIL: {text}");
}

static void Refused(Action action, [CallerArgumentExpression(nameof(action))] string text = "")
{
    try { action(); }
    catch (InvalidCombatActionException) { return; }
    throw new Exception($"FAIL, не отклонено: {text}");
}

static Battle NewBattle(int seed = 1) => new(TextReader.Null, TextWriter.Null, seed);

static Battle Placed()
{
    var battle = NewBattle();
    for (int i = 0; i < 4; i++)
    {
        Check(battle.Deploy(battle.PlayerSquad, battle.PlayerSquad.Units[i], 2, i * 2));
        Check(battle.Deploy(battle.EnemySquad, battle.EnemySquad.Units[i], 6, i * 2));
    }
    return battle;
}

// Расстановка
{
    var battle = NewBattle();
    var mine = battle.PlayerSquad;
    Check(!battle.Deploy(mine, mine.Units[W], 3, 0));  // не своя треть
    Check(!battle.Deploy(mine, mine.Units[W], 0, 9));  // вне поля
    Check(battle.Deploy(mine, mine.Units[W], 0, 0));
    Check(!battle.Deploy(mine, mine.Units[W], 0, 1));  // уже на поле
    Check(!battle.Deploy(mine, mine.Units[A], 0, 0));  // занято

    for (int seed = 0; seed < 200; seed++)
    {
        var random = NewBattle(seed);
        new ComputerPlayer(random.EnemySquad, TextWriter.Null, seed).DeploySquad(random);
        foreach (var unit in random.EnemySquad.Units)
            Check(unit.X is >= 6 and <= 8 && random.Field.GetUnitAt(unit.X, unit.Y) == unit);
    }
}

// Правила хода
{
    var battle = Placed();
    var warrior = battle.PlayerSquad.Units[W];
    var target = battle.EnemySquad.Units[W];
    battle.PlayerSquad.StartRound();
    battle.EnemySquad.StartRound();
    Refused(() => battle.Attack(warrior, target));   // вне радиуса
    Check(!warrior.HasActed);
    Refused(() => battle.Move(warrior, 6, 0));       // занято
    Refused(() => battle.Move(warrior, -1, 0));      // вне поля
    Refused(() => battle.Move(warrior, 2, 5));       // дальше хода
    battle.Move(warrior, 5, 0);
    Refused(() => battle.Move(warrior, 4, 0));       // второе перемещение
    battle.Attack(warrior, target);
    Check(target.Health == 75);
    Refused(() => battle.Attack(warrior, target));   // второе действие
}

// Эффекты
{
    var battle = Placed();
    var victim = battle.EnemySquad.Units[A];
    victim.AddEffect(new Poison());
    for (int round = 0; round < 4; round++) victim.StartRound();
    Check(victim.Health == 45 && victim.Effects.Count == 0);

    victim.AddEffect(new Stun());
    Check(!victim.CanAct);
    victim.EndTurn(TickMoment.EnemyTurnEnd);
    Check(victim.IsStunned);
    victim.EndTurn(TickMoment.OwnTurnEnd);
    Check(!victim.IsStunned);

    var tank = battle.PlayerSquad.Units[W];
    tank.AddEffect(new Shield());
    var copy = tank.Clone();
    tank.TakeDamage(25);
    Check(tank.Health == 85 && copy.Health == 100);
}

// Воскрешение
{
    var battle = Placed();
    var healer = battle.PlayerSquad.Units[H];
    var mage = battle.PlayerSquad.Units[M];
    Refused(() => battle.UseAbility(healer, 0, mage));  // живой
    mage.LoseHealth(1000);
    Check(mage.Health == 0 && !mage.IsAlive);
    Refused(() => battle.UseAbility(healer, 1, mage));  // лечить погибшего
    battle.UseAbility(healer, 0, mage);
    Check(mage.IsAlive && mage.Health == 32 && !mage.CanAct);
    mage.StartRound();
    healer.StartRound();
    Check(mage.CanAct);
    Refused(() => battle.UseAbility(healer, 0, mage));  // перезарядка
    mage.LoseHealth(1000);
    for (int round = 0; round < 3; round++) mage.StartRound();
    Check(mage.CanRevive);
    mage.StartRound();
    Check(!mage.CanRevive);
}

// Два ИИ играют друг против друга: каждая партия должна заканчиваться.
for (int seed = 0; seed < 5000; seed++)
{
    var battle = NewBattle(seed);
    var first = new ComputerPlayer(battle.PlayerSquad, TextWriter.Null, seed);
    var second = new ComputerPlayer(battle.EnemySquad, TextWriter.Null, seed + 10000);
    for (int i = 0; i < 4; i++)
        Check(battle.Deploy(battle.PlayerSquad, battle.PlayerSquad.Units[i], 1, i * 2));
    second.DeploySquad(battle);
    for (int round = 0; !battle.IsFinished && round < 200; round++)
    {
        battle.PlayerSquad.StartRound();
        battle.EnemySquad.StartRound();
        foreach (var player in new[] { first, second })
        {
            if (battle.IsFinished) break;
            player.TakeTurn(battle);
            battle.EndTurn(player.Squad);
        }
    }
    if (!battle.IsFinished) throw new Exception($"seed {seed}: партия не закончилась");
}

Console.WriteLine("All rule tests passed");
