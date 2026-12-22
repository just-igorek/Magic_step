namespace MagicStep;

/// <summary>Отряд: ровно по одному юниту каждого класса.</summary>
public sealed class Squad(bool enemySide)
{
    public const int Size = 4;
    private readonly List<BaseUnit> _units = [];

    public IReadOnlyList<BaseUnit> Units => _units;
    public bool IsComplete => _units.Count == Size;
    public bool IsDefeated => AliveCount == 0;
    public int AliveCount => _units.Count(u => u.IsAlive);
    public int DamageTaken => _units.Sum(u => u.DamageTaken);
    public bool Contains(BaseUnit unit) => _units.Any(u => ReferenceEquals(u, unit));

    public bool Add(BaseUnit unit)
    {
        if (IsComplete || _units.Any(u => u.ClassName == unit.ClassName)) return false;
        unit.IsEnemySide = enemySide;
        _units.Add(unit);
        return true;
    }

    /// <summary>Ближайший живой; при равенстве — самый раненый.</summary>
    public BaseUnit? NearestTo(BaseUnit unit)
        => _units.Where(u => u.IsAlive)
            .OrderBy(u => BaseUnit.Distance(unit.X, unit.Y, u.X, u.Y))
            .ThenBy(u => u.Health)
            .FirstOrDefault();

    public void StartRound() => _units.ForEach(u => u.StartRound());
    public void EndTurn(TickMoment moment) => _units.ForEach(u => u.EndTurn(moment));

    /// <summary>Стандартный состав: воин, лучник, маг, медик.</summary>
    public static Squad CreateStandard(bool enemy)
    {
        var squad = new Squad(enemy);
        uint id = enemy ? 5u : 1u;
        squad.Add(new Warrior(id, enemy ? "Вражеский воин" : "Воин"));
        squad.Add(new Archer(id + 1, enemy ? "Вражеский лучник" : "Лучник"));
        squad.Add(new Mage(id + 2, enemy ? "Вражеский маг" : "Маг"));
        squad.Add(new Healer(id + 3, enemy ? "Вражеский медик" : "Медик"));
        return squad;
    }
}
