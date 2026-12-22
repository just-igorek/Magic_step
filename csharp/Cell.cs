namespace MagicStep;

/// <summary>Клетка хранит ссылку на юнита, но не владеет им.</summary>
public sealed class Cell(int x, int y)
{
    public int X { get; } = x;
    public int Y { get; } = y;
    public BaseUnit? Occupant { get; private set; }
    public bool IsEmpty => Occupant is null;

    public bool SetUnit(BaseUnit unit)
    {
        if (!IsEmpty) return false;
        Occupant = unit;
        return true;
    }

    public void RemoveUnit() => Occupant = null;

    // Три символа: ".", буква юнита (строчная — противник), "x" перед буквой — тело.
    public override string ToString()
    {
        if (Occupant is null) return " . ";
        var symbol = Occupant.IsEnemySide ? char.ToLowerInvariant(Occupant.Symbol) : Occupant.Symbol;
        return $"{(Occupant.IsAlive ? ' ' : 'x')}{symbol} ";
    }
}
