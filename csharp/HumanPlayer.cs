namespace MagicStep;

public sealed class HumanPlayer(Squad squad, TextReader input, TextWriter output) : Player(squad)
{
    private string Read(string prompt)
    {
        output.Write(prompt);
        output.Flush();
        var line = input.ReadLine() ?? throw new QuitGameException();
        var word = string.Concat(line.Where(c => !char.IsWhiteSpace(c)));
        if (word is "q" or "Q") throw new QuitGameException();
        return word;
    }

    // Разбирает клетку вида "B3"; без проверки границ поля.
    private static (int X, int Y)? ParseCell(string text)
    {
        if (text.Length is < 2 or > 3 || !char.IsAsciiLetter(text[0])
            || !text.Skip(1).All(char.IsAsciiDigit))
            return null;
        return (char.ToUpperInvariant(text[0]) - 'A', int.Parse(text[1..]) - 1);
    }

    private static int? ParseIndex(string text, int count)
        => Enumerable.Range(0, count).Where(i => text == (i + 1).ToString())
            .Select(i => (int?)i).FirstOrDefault();

    private static bool HasOptions(BaseUnit unit)
        => unit.IsAlive && !unit.IsStunned && !(unit.HasMoved && unit.HasActed);

    public override void DeploySquad(Battle battle)
    {
        output.WriteLine("\nРасставьте отряд в левой трети поля: столбцы A–C, строки 1–9 (q — выход).");
        foreach (var unit in Squad.Units)
        {
            while (true)
            {
                output.WriteLine(battle.Field);
                if (ParseCell(Read($"Клетка для юнита «{unit.Title}»: ")) is not var (x, y))
                    output.WriteLine("Введите клетку, например B3.");
                else if (!battle.Field.IsValidPosition(x, y))
                    output.WriteLine("Нельзя: клетка вне поля.");
                else if (x >= Battle.ZoneWidth)
                    output.WriteLine("Нельзя: это не ваша треть поля.");
                else if (!battle.Deploy(Squad, unit, x, y))
                    output.WriteLine("Нельзя: клетка занята.");
                else break;
            }
        }
    }

    public override void TakeTurn(Battle battle)
    {
        output.WriteLine("\n--- Ваш ход ---");
        while (!battle.IsFinished)
        {
            if (!Squad.Units.Any(HasOptions)) return;
            battle.Print(output);
            for (int i = 0; i < Squad.Units.Count; i++)
            {
                var candidate = Squad.Units[i];
                var status = !candidate.IsAlive ? " — погиб"
                    : candidate.IsStunned ? " — оглушён"
                    : !HasOptions(candidate) ? " — ход сделан"
                    : candidate.HasMoved ? " — уже перемещался"
                    : candidate.HasActed ? " — уже действовал"
                    : "";
                output.WriteLine($"{i + 1}) {candidate.Title}{status}");
            }
            var command = Read("Юнит (1-4), e — закончить ход, q — выход: ");
            if (command is "e" or "E") return;
            if (ParseIndex(command, Squad.Units.Count) is not { } index)
            {
                output.WriteLine("Неизвестная команда.");
                continue;
            }
            var unit = Squad.Units[index];
            if (!unit.IsAlive) output.WriteLine("Нельзя: юнит погиб.");
            else if (unit.IsStunned) output.WriteLine("Нельзя: юнит оглушён.");
            else if (!HasOptions(unit))
                output.WriteLine("Нельзя: этот юнит уже действовал в этом раунде.");
            else ControlUnit(battle, unit);
        }
    }

    private void ControlUnit(Battle battle, BaseUnit unit)
    {
        while (HasOptions(unit) && !battle.IsFinished)
        {
            output.WriteLine($"\n{unit.Title} на {Battle.CellName(unit.X, unit.Y)} " +
                             $"(ход {unit.MoveRange}, радиус {unit.Range})");
            var command = Read("1 переместиться, 2 атаковать, 3 способность, 4 пропустить, " +
                               "i сведения, 0 назад: ");
            try
            {
                switch (command)
                {
                    case "0": return;
                    case "1": MoveMenu(battle, unit); break;
                    case "2": AttackMenu(battle, unit); break;
                    case "3": AbilityMenu(battle, unit); break;
                    case "4": battle.Skip(unit); return;
                    case "i":
                        output.WriteLine(unit.Describe());
                        foreach (var ability in unit.Abilities)
                            output.WriteLine($"  {ability.Name}: перезарядка {ability.Remaining}");
                        break;
                    default: output.WriteLine("Неизвестная команда."); break;
                }
            }
            catch (InvalidCombatActionException error)
            {
                output.WriteLine($"Нельзя: {error.Message}.");
            }
        }
    }

    private void MoveMenu(Battle battle, BaseUnit unit)
    {
        if (unit.HasMoved)
            throw new InvalidCombatActionException("этот юнит уже перемещался в этом раунде");
        var text = Read("Куда (например D5), 0 — назад: ");
        if (text == "0") return;
        if (ParseCell(text) is not var (x, y))
        {
            output.WriteLine("Введите клетку, например D5.");
            return;
        }
        battle.Move(unit, x, y);
        battle.Print(output);
    }

    private BaseUnit? ChooseTarget(Battle battle, BaseUnit unit)
    {
        var targets = battle.Opponent(Squad).Units.Concat(Squad.Units).ToList();
        for (int i = 0; i < targets.Count; i++)
        {
            var target = targets[i];
            output.WriteLine($"{i + 1}) {(Squad.Contains(target) ? "свой" : "враг")} {target.Title} " +
                             $"{Battle.CellName(target.X, target.Y)}, HP {target.Health}, расстояние " +
                             $"{BaseUnit.Distance(unit.X, unit.Y, target.X, target.Y)}" +
                             $"{(unit.CanReach(target) ? "" : " (вне радиуса)")}" +
                             $"{(target.IsAlive ? "" : " (тело)")}");
        }
        return ParseIndex(Read("Цель (номер), 0 — назад: "), targets.Count) is { } index
            ? targets[index]
            : null;
    }

    private void AttackMenu(Battle battle, BaseUnit unit)
    {
        if (unit.HasActed)
            throw new InvalidCombatActionException("этот юнит уже действовал в этом раунде");
        if (ChooseTarget(battle, unit) is { } target)
            output.WriteLine(battle.Attack(unit, target));
    }

    private void AbilityMenu(Battle battle, BaseUnit unit)
    {
        if (unit.HasActed)
            throw new InvalidCombatActionException("этот юнит уже действовал в этом раунде");
        for (int i = 0; i < unit.Abilities.Count; i++)
        {
            var ability = unit.Abilities[i];
            var cooldown = ability.IsReady ? "" : $" (перезарядка: {ability.Remaining})";
            output.WriteLine($"{i + 1}) {ability.Name}{cooldown}");
        }
        if (ParseIndex(Read("Способность (номер), 0 — назад: "), unit.Abilities.Count) is not { } index)
            return;
        if (!unit.Abilities[index].IsReady)
            throw new InvalidCombatActionException("способность на перезарядке");
        if (ChooseTarget(battle, unit) is { } target)
            output.WriteLine(battle.UseAbility(unit, index, target));
    }
}
