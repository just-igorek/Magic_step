using System.Text;

namespace Battle;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        Console.WriteLine("===== LAB 06: C# =====");

        var warrior = new Warrior(20, "Sentinel", 100, 0, 0);
        var healer = new Healer(21, "Medic", 80, 1, 0);

        // Перегрузка методов.
        warrior.TakeDamage(5);
        warrior.TakeDamage(new Damage(12));

        // Перегруженные операторы, равенство и хеш-код.
        var light = new Damage(8);
        var heavy = new Damage(15);
        var combined = light + heavy;
        combined += new Damage(2);
        var critical = combined * 2;
        critical *= 2;
        Console.WriteLine($"Damage: {combined}; critical: {critical}");
        Console.WriteLine($"Comparison: {light < heavy}; equality: {light == new Damage(8)}");
        Console.WriteLine($"Hash code: {light.GetHashCode()}");

        // Обобщённый метод с ограничением INumber<T>.
        Console.WriteLine($"Scaled damage: {CombatMath.Scale(10, 3)}");

        // Обобщённый класс с ограничением интерфейсом ICombatant.
        var roster = new CombatRoster<ICombatant>();
        roster.Add(warrior);
        roster.Add(healer);
        roster.Sort();

        Console.WriteLine($"Combat roster ({roster.Count}):");
        foreach (var member in roster.Members)
            Console.WriteLine($" - {member.CombatAction()}");

        healer.Support(warrior);
        Console.WriteLine($"Warrior HP after support: {warrior.Health}");
    }
}
