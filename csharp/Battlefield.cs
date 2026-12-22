using System.Text;

namespace MagicStep;

public sealed class Battlefield
{
    private readonly Cell[,] _cells;

    public Battlefield(int width, int height)
    {
        if (width <= 0 || height <= 0) throw new ArgumentOutOfRangeException(nameof(width));
        Width = width;
        Height = height;
        _cells = new Cell[height, width];
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
                _cells[y, x] = new Cell(x, y);
    }

    public int Width { get; }
    public int Height { get; }
    public bool IsValidPosition(int x, int y) => x >= 0 && x < Width && y >= 0 && y < Height;
    public bool IsFree(int x, int y) => IsValidPosition(x, y) && _cells[y, x].IsEmpty;
    public BaseUnit? GetUnitAt(int x, int y) => IsValidPosition(x, y) ? _cells[y, x].Occupant : null;

    /// <summary>Ставит юнита на клетку и сообщает ему координаты.</summary>
    public bool PlaceUnit(BaseUnit unit, int x, int y)
    {
        if (!IsValidPosition(x, y) || !_cells[y, x].SetUnit(unit)) return false;
        unit.MoveTo(x, y);
        return true;
    }

    public bool MoveUnit(BaseUnit unit, int x, int y)
    {
        if (!IsFree(x, y) || GetUnitAt(unit.X, unit.Y) != unit) return false;
        RemoveUnit(unit.X, unit.Y);
        return PlaceUnit(unit, x, y);
    }

    public void RemoveUnit(int x, int y)
    {
        if (IsValidPosition(x, y)) _cells[y, x].RemoveUnit();
    }

    public override string ToString()
    {
        var builder = new StringBuilder("   ");
        for (int x = 0; x < Width; x++) builder.Append(' ').Append((char)('A' + x)).Append(' ');
        for (int y = 0; y < Height; y++)
        {
            builder.AppendLine().Append($"{y + 1,2} ");
            for (int x = 0; x < Width; x++) builder.Append(_cells[y, x]);
        }
        return builder.ToString();
    }
}
