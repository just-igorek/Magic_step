namespace MagicStep;

/// <summary>Тип-значение, представляющий величину урона.</summary>
public readonly struct Damage : IEquatable<Damage>, IComparable<Damage>
{
    public Damage(int amount)
    {
        Amount = Math.Max(0, amount);
    }

    public int Amount { get; }

    public static Damage operator +(Damage left, Damage right)
        => new(left.Amount + right.Amount);

    public static Damage operator -(Damage left, Damage right)
        => new(left.Amount - right.Amount);

    public static Damage operator *(Damage value, int multiplier)
        => new(value.Amount * multiplier);

    public static Damage operator *(int multiplier, Damage value)
        => value * multiplier;

    public static bool operator ==(Damage left, Damage right)
        => left.Equals(right);

    public static bool operator !=(Damage left, Damage right)
        => !left.Equals(right);

    public static bool operator <(Damage left, Damage right)
        => left.Amount < right.Amount;

    public static bool operator >(Damage left, Damage right)
        => left.Amount > right.Amount;

    public static bool operator <=(Damage left, Damage right)
        => left.Amount <= right.Amount;

    public static bool operator >=(Damage left, Damage right)
        => left.Amount >= right.Amount;

    public bool Equals(Damage other) => Amount == other.Amount;

    public override bool Equals(object? obj)
        => obj is Damage other && Equals(other);

    public override int GetHashCode() => Amount.GetHashCode();

    public int CompareTo(Damage other) => Amount.CompareTo(other.Amount);

    public override string ToString() => Amount.ToString();
}
