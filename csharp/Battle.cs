using System.Text;

namespace MagicStep;

/// <summary>Контроллер боя: владеет полем, отрядами и сторонами, проверяет правила.</summary>
public sealed class Battle
{
    public const int FieldSize = 9;
    public const int ZoneWidth = FieldSize / 3; // треть поля для расстановки

    private readonly TextWriter _out;
    private readonly Player[] _players;

    public Battle(TextReader input, TextWriter output, int seed)
    {
        _out = output;
        _players =
        [
            new HumanPlayer(PlayerSquad, input, output),
            new ComputerPlayer(EnemySquad, output, seed)
        ];
    }

    public Battlefield Field { get; } = new(FieldSize, FieldSize);
    public Squad PlayerSquad { get; } = Squad.CreateStandard(false);
    public Squad EnemySquad { get; } = Squad.CreateStandard(true);
    public int Round { get; private set; }
    public bool IsFinished => PlayerSquad.IsDefeated || EnemySquad.IsDefeated;

    public Squad? Winner => PlayerSquad.IsDefeated == EnemySquad.IsDefeated
        ? null
        : PlayerSquad.IsDefeated ? EnemySquad : PlayerSquad;

    public Squad Opponent(Squad squad) => squad == PlayerSquad ? EnemySquad : PlayerSquad;
    private Squad SquadOf(BaseUnit unit) => PlayerSquad.Contains(unit) ? PlayerSquad : EnemySquad;

    public static string CellName(int x, int y) => $"{(char)('A' + x)}{y + 1}";

    /// <summary>Левая треть поля — игрок, правая — компьютер.</summary>
    public bool Deploy(Squad squad, BaseUnit unit, int x, int y)
    {
        if (!squad.Contains(unit)) return false;
        if (Field.GetUnitAt(unit.X, unit.Y) == unit) return false; // уже стоит на поле
        var inZone = squad == EnemySquad ? x >= FieldSize - ZoneWidth : x < ZoneWidth;
        return inZone && Field.PlaceUnit(unit, x, y);
    }

    public void DeploySquads()
    {
        foreach (var player in _players) player.DeploySquad(this);
    }

    public void PlayRound()
    {
        Round++;
        _out.WriteLine($"\n========== Раунд {Round} ==========");
        PlayerSquad.StartRound(); // эффекты и перезарядки
        EnemySquad.StartRound();
        foreach (var player in _players)
        {
            if (IsFinished) break;
            player.TakeTurn(this);
            EndTurn(player.Squad);
        }
    }

    public void EndTurn(Squad squad)
    {
        squad.EndTurn(TickMoment.OwnTurnEnd);
        Opponent(squad).EndTurn(TickMoment.EnemyTurnEnd);
    }

    public void Move(BaseUnit unit, int x, int y)
    {
        if (!unit.IsAlive) throw new InvalidCombatActionException("погибший юнит не может ходить");
        if (unit.IsStunned) throw new InvalidCombatActionException("юнит оглушён");
        if (unit.HasMoved)
            throw new InvalidCombatActionException("этот юнит уже перемещался в этом раунде");
        if (!Field.IsValidPosition(x, y)) throw new InvalidCombatActionException("клетка вне поля");
        if (!Field.IsFree(x, y)) throw new InvalidCombatActionException("клетка занята");
        if (!unit.CanMove(x, y))
            throw new InvalidCombatActionException($"слишком далеко: дальность хода {unit.MoveRange}");
        if (!Field.MoveUnit(unit, x, y))
            throw new InvalidCombatActionException("переместиться не удалось");
    }

    private static void RequireAction(BaseUnit unit)
    {
        if (!unit.IsAlive)
            throw new InvalidCombatActionException("погибший юнит не может действовать");
        if (unit.IsStunned) throw new InvalidCombatActionException("юнит оглушён");
        if (unit.HasActed)
            throw new InvalidCombatActionException("этот юнит уже действовал в этом раунде");
    }

    public string Attack(BaseUnit unit, BaseUnit target)
    {
        RequireAction(unit);
        if (!target.IsAlive) throw new InvalidCombatActionException("нельзя атаковать погибшего");
        if (SquadOf(unit).Contains(target))
            throw new InvalidCombatActionException("нельзя атаковать союзника");
        if (!unit.CanReach(target)) throw new InvalidCombatActionException("цель вне радиуса");
        return unit.Strike(target);
    }

    public string UseAbility(BaseUnit unit, int index, BaseUnit target)
    {
        RequireAction(unit);
        if (!unit.CanReach(target)) throw new InvalidCombatActionException("цель вне радиуса");
        return unit.UseAbility(index, target, SquadOf(unit).Contains(target));
    }

    public void Skip(BaseUnit unit) => unit.Skip();

    public string Summary()
    {
        var text = new StringBuilder();
        if (Winner is { } winner)
            text.AppendLine(winner == PlayerSquad
                ? "Победа! Отряд игрока победил."
                : "Поражение. Победил компьютер.");
        else
            text.AppendLine(IsFinished ? "Ничья: оба отряда погибли." : "Бой не окончен.");
        text.AppendLine($"Раундов: {Round}");
        text.AppendLine($"Отряд игрока: в живых {PlayerSquad.AliveCount}, получено урона {PlayerSquad.DamageTaken}");
        text.AppendLine($"Отряд компьютера: в живых {EnemySquad.AliveCount}, получено урона {EnemySquad.DamageTaken}");
        return text.ToString();
    }

    public void Print(TextWriter output)
    {
        output.WriteLine();
        output.WriteLine(Field);
        output.WriteLine("Заглавные — ваши, строчные — противника, x — тело. " +
                         "W воин, A лучник, M маг, H медик.");
        foreach (var squad in new[] { PlayerSquad, EnemySquad })
        {
            output.WriteLine(squad == PlayerSquad ? "Ваш отряд:" : "Противник:");
            foreach (var unit in squad.Units)
            {
                output.Write($"  {unit.Symbol} {unit.Title} {CellName(unit.X, unit.Y)}  " +
                             $"HP {unit.Health}/{unit.MaxHealth}");
                if (!unit.IsAlive)
                    output.Write(unit.CanRevive ? "  погиб (можно воскресить)" : "  погиб");
                foreach (var effect in unit.Effects)
                    output.Write($"  [{effect.Name} {effect.Duration}]");
                output.WriteLine();
            }
        }
    }
}
