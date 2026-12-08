using System.Numerics;

namespace Battle;

/// <summary>Общие числовые операции для расчётов боевых характеристик.</summary>
public static class CombatMath
{
    public static T Scale<T>(T value, T multiplier)
        where T : INumber<T>
    {
        return value * multiplier;
    }
}
