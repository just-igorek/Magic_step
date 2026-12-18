using System.Linq;

namespace Battle;

internal static class Program
{
    private static void PrintAll<T>(IEnumerable<T> values)
    {
        Console.WriteLine(string.Join(" ", values));
    }

    private static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;
        Console.WriteLine("===== LAB 07: C# =====");

        int[] initiative = [8, 12, 5, 10];
        Span<int> initiativeWindow = initiative.AsSpan();
        Console.WriteLine($"Initiative total: {initiativeWindow.ToArray().Sum()}");

        var units = new List<BaseUnit>
        {
            new Warrior(1, "Sentinel", 100, 0, 0),
            new Archer(2, "Ranger", 75, 1, 0),
            new Mage(3, "Invoker", 65, 2, 0),
            new Healer(4, "Medic", 85, 3, 0)
        };

        var waitingList = new LinkedList<string>(
            new[] { "Ranger", "Sentinel", "Medic" });
        var unitPower = new SortedDictionary<string, int>
        {
            ["Sentinel"] = 90,
            ["Ranger"] = 70,
            ["Medic"] = 45,
            ["Invoker"] = 95
        };

        units.Sort((left, right) =>
            string.Compare(left.Name, right.Name, StringComparison.Ordinal));
        var foundUnit = units.Find(unit => unit.Name.StartsWith("Sen", StringComparison.Ordinal));
        Console.WriteLine($"Found unit: {foundUnit?.Name ?? "none"}");
        Console.WriteLine($"Contains Medic: {waitingList.Contains("Medic")}");

        var weakest = unitPower.MinBy(pair => pair.Value);
        var strongest = unitPower.MaxBy(pair => pair.Value);
        Console.WriteLine($"Weakest: {weakest.Key}, strongest: {strongest.Key}");

        var copiedUnits = units.ToList();
        var healthyUnits = units.Where(unit => unit.IsAlive && unit.Health > 70).ToList();
        var healthValues = units.Select(unit => unit.Health).ToArray();
        Console.WriteLine($"Copied units: {copiedUnits.Count}, healthy selection: {healthyUnits.Count}");
        Console.WriteLine($"HP range: {healthValues.Min()} .. {healthValues.Max()}");

        waitingList.Remove("Ranger");
        units.RemoveAll(unit => !unit.IsAlive);
        Console.WriteLine($"Queue after removal: {waitingList.Count}");

        var activeNames = units.Where(unit => unit.IsAlive).Select(unit => unit.Name);
        Console.WriteLine($"Active units: {string.Join(" ", activeNames)}");
        Console.WriteLine($"Healing needed: {units.Any(unit => unit.Health < 80)}");

        CombatAction[] actions =
        [
            new PhysicalAction(new Damage(18)),
            new SpellAction(new Damage(30), "fire"),
            new HealingAction(20)
        ];

        foreach (var action in actions)
        {
            var description = action switch
            {
                PhysicalAction physical => $"Physical hit: {physical.Damage}",
                SpellAction spell => $"{spell.Element} spell: {spell.Damage}",
                HealingAction healing => $"Healing: {healing.Points}",
                _ => "Unknown action"
            };
            Console.WriteLine(description);
        }

        int healthLimit = 70;
        Func<BaseUnit, bool> belowLimit = unit => unit.Health < healthLimit;
        healthLimit = 90;
        Console.WriteLine($"Captured variable after change: {units.Count(belowLimit)}");

        var rewards = new RewardCalculator(defeatedEnemies => defeatedEnemies * 10);
        Console.WriteLine($"Standard reward: {rewards.Calculate(4)} gold");
        rewards.Policy = defeatedEnemies => defeatedEnemies * 15;
        Console.WriteLine($"Elite reward: {rewards.Calculate(4)} gold");

        PrintAll(new List<int> { 10, 20, 30 });
        PrintAll(new LinkedList<string>(new[] { "tank", "ranged", "support" }));

        var registry = new UnitRegistry(new BaseUnit[]
        {
            new Warrior(10, "Guardian", 100, 0, 0),
            new Mage(11, "Wizard", 60, 1, 0)
        });
        Console.WriteLine($"Wounded units (<80 HP): {registry.CountBelow(80)}");
    }
}
