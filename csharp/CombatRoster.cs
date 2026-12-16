namespace Battle;

/// <summary>Коллекция бойцов, реализующих боевой интерфейс.</summary>
public sealed class CombatRoster<T> where T : ICombatant
{
    private readonly List<T> _members = [];

    public int Count => _members.Count;

    public void Add(T combatant)
    {
        ArgumentNullException.ThrowIfNull(combatant);
        _members.Add(combatant);
    }

    public void Sort()
        => _members.Sort((left, right) => left.CompareTo(right));

    public IReadOnlyList<T> Members => _members;
}
