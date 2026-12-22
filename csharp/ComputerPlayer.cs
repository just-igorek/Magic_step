namespace MagicStep;

/// <summary>Простой ИИ: добить, применить способность, атаковать, подойти.</summary>
public sealed class ComputerPlayer(Squad squad, TextWriter output, int seed) : Player(squad)
{
    private readonly Random _random = new(seed);

    /// <summary>Случайные свободные клетки в правой трети поля.</summary>
    public override void DeploySquad(Battle battle)
    {
        var cells = (from y in Enumerable.Range(0, Battle.FieldSize)
                     from x in Enumerable.Range(Battle.FieldSize - Battle.ZoneWidth, Battle.ZoneWidth)
                     select (x, y)).ToArray();
        _random.Shuffle(cells);
        for (int i = 0; i < Squad.Units.Count; i++)
            battle.Deploy(Squad, Squad.Units[i], cells[i].x, cells[i].y);
    }

    public override void TakeTurn(Battle battle)
    {
        output.WriteLine("\n--- Ход компьютера ---");
        foreach (var unit in Squad.Units)
        {
            if (battle.IsFinished) return;
            if (!unit.IsAlive) continue;
            if (unit.IsStunned)
            {
                output.WriteLine($"{unit.Name} оглушён и пропускает ход.");
                continue;
            }
            bool Act() => TryAttack(battle, unit, true) || TryAbility(battle, unit)
                          || TryAttack(battle, unit, false);
            var acted = Act();
            if (battle.Opponent(Squad).NearestTo(unit) is { } enemy && !unit.CanReach(enemy))
                Approach(battle, unit);
            if (!acted) Act();
        }
    }

    // Применяет первую готовую способность к самой раненой подходящей цели.
    private bool TryAbility(Battle battle, BaseUnit unit)
    {
        if (!unit.CanAct) return false;
        for (int i = 0; i < unit.Abilities.Count; i++)
        {
            var ability = unit.Abilities[i];
            if (!ability.IsReady) continue;
            var target = battle.Opponent(Squad).Units.Concat(Squad.Units)
                .Where(t => unit.CanReach(t) && ability.Strategy.CanTarget(t, Squad.Contains(t))
                            && ability.Strategy.IsUseful(t))
                .OrderBy(t => t.Health)
                .FirstOrDefault();
            if (target is null) continue;
            output.WriteLine(battle.UseAbility(unit, i, target));
            return true;
        }
        return false;
    }

    private bool TryAttack(Battle battle, BaseUnit unit, bool onlyKill)
    {
        if (!unit.CanAct) return false;
        var target = battle.Opponent(Squad).Units
            .Where(t => t.IsAlive && unit.CanReach(t) && (!onlyKill || t.Health <= unit.Power.Amount))
            .OrderBy(t => t.Health)
            .FirstOrDefault();
        if (target is null) return false;
        output.WriteLine(battle.Attack(unit, target));
        return true;
    }

    // Поиск в ширину по свободным клеткам: делает первый ход кратчайшего пути к позиции,
    // из которой враг достижим. Тела и юниты можно перепрыгнуть, но не занять.
    private void Approach(Battle battle, BaseUnit unit)
    {
        if (battle.Opponent(Squad).NearestTo(unit) is not { } enemy || unit.HasMoved) return;

        var first = new Dictionary<(int X, int Y), (int X, int Y)>
        {
            [(unit.X, unit.Y)] = (unit.X, unit.Y)
        };
        var layer = new List<(int X, int Y)> { (unit.X, unit.Y) };
        for (var start = true; layer.Count > 0; start = false)
        {
            var next = new List<(int X, int Y)>();
            (int X, int Y)? goal = null;
            var goalDistance = -1;
            foreach (var from in layer)
                for (int y = 0; y < Battle.FieldSize; y++)
                    for (int x = 0; x < Battle.FieldSize; x++)
                    {
                        if (first.ContainsKey((x, y)) || !battle.Field.IsFree(x, y)
                            || BaseUnit.Distance(from.X, from.Y, x, y) > unit.MoveRange)
                            continue;
                        first[(x, y)] = start ? (x, y) : first[from];
                        next.Add((x, y));
                        // Из подходящих позиций берём самую дальнюю от врага.
                        var distance = BaseUnit.Distance(x, y, enemy.X, enemy.Y);
                        if (distance <= unit.Range && distance > goalDistance)
                        {
                            goal = (x, y);
                            goalDistance = distance;
                        }
                    }
            if (goal is { } found)
            {
                var (toX, toY) = first[found];
                battle.Move(unit, toX, toY);
                output.WriteLine($"{unit.Name} переходит на {Battle.CellName(toX, toY)}.");
                return;
            }
            layer = next;
        }
    }
}
