namespace Battle;

internal sealed class UnitRegistry
{
    private readonly List<BaseUnit> _units;

    public UnitRegistry(IEnumerable<BaseUnit> units) => _units = units.ToList();

    public int CountBelow(int threshold) =>
        _units.Count(unit => unit.Health < threshold);
}
