using System.Linq;

namespace Battle;

internal abstract record CombatAction;
internal sealed record PhysicalAction(Damage Damage) : CombatAction;
internal sealed record SpellAction(Damage Damage, string Element) : CombatAction;
internal sealed record HealingAction(int Points) : CombatAction;

internal sealed class FineCalculator
{
    public Func<int, int> Policy { get; set; }

    public FineCalculator(Func<int, int> policy) => Policy = policy;

    public int Calculate(int days) => Policy(days);
}

internal sealed class UnitRegistry
{
    private readonly List<BaseUnit> _units;

    public UnitRegistry(IEnumerable<BaseUnit> units) => _units = units.ToList();

    // Лямбда обращается к полю экземпляра (неявный доступ к this).
    public int CountBelow(int threshold) =>
        _units.Count(unit => unit.Health < threshold);
}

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

        // Массив фиксированного размера и Span как невладеющее окно.
        int[] initiative = [8, 12, 5, 10];
        Span<int> initiativeWindow = initiative.AsSpan();
        Console.WriteLine($"Initiative total: {initiativeWindow.ToArray().Sum()}");

        // List<BaseUnit> хранит экземпляры разных производных классов.
        var units = new List<BaseUnit>
        {
            new Warrior(1, "Sentinel", 100, 0, 0),
            new Archer(2, "Ranger", 75, 1, 0),
            new Mage(3, "Invoker", 65, 2, 0),
            new Healer(4, "Medic", 85, 3, 0)
        };

        // LinkedList для очереди, SortedDictionary для упорядоченных характеристик.
        var waitingList = new LinkedList<string>(
            new[] { "Ranger", "Sentinel", "Medic" });
        var unitPower = new SortedDictionary<string, int>
        {
            ["Sentinel"] = 90,
            ["Ranger"] = 70,
            ["Medic"] = 45,
            ["Invoker"] = 95
        };

        // Сортировка и поиск с делегатами-лямбдами.
        units.Sort((left, right) =>
            string.Compare(left.Name, right.Name, StringComparison.Ordinal));
        var foundUnit = units.Find(unit => unit.Name.StartsWith("Sen", StringComparison.Ordinal));
        Console.WriteLine($"Found unit: {foundUnit?.Name ?? "none"}");
        Console.WriteLine($"Contains Medic: {waitingList.Contains("Medic")}");

        var weakest = unitPower.MinBy(pair => pair.Value);
        var strongest = unitPower.MaxBy(pair => pair.Value);
        Console.WriteLine($"Weakest: {weakest.Key}, strongest: {strongest.Key}");

        // Копирование и фильтрация через LINQ.
        var copiedUnits = units.ToList();
        var healthyUnits = units.Where(unit => unit.IsAlive && unit.Health > 70).ToList();
        var healthValues = units.Select(unit => unit.Health).ToArray();
        Console.WriteLine($"Copied units: {copiedUnits.Count}, healthy selection: {healthyUnits.Count}");
        Console.WriteLine($"HP range: {healthValues.Min()} .. {healthValues.Max()}");

        // Удаление элементов по условию.
        waitingList.Remove("Ranger");
        units.RemoveAll(unit => !unit.IsAlive);
        Console.WriteLine($"Queue after removal: {waitingList.Count}");

        // Where и Select формируют LINQ-последовательность.
        var activeNames = units.Where(unit => unit.IsAlive).Select(unit => unit.Name);
        Console.WriteLine($"Active units: {string.Join(" ", activeNames)}");
        Console.WriteLine($"Healing needed: {units.Any(unit => unit.Health < 80)}");

        // Аналог std::variant: иерархия record + pattern matching switch.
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

        // C# замыкает саму переменную: изменение видно лямбде.
        int healthLimit = 70;
        Func<BaseUnit, bool> belowLimit = unit => unit.Health < healthLimit;
        healthLimit = 90;
        Console.WriteLine($"Captured variable after change: {units.Count(belowLimit)}");

        // Func хранит поведение, которое можно заменить другой лямбдой.
        var fines = new FineCalculator(days => days * 10);
        Console.WriteLine($"Standard fine: {fines.Calculate(4)}");
        fines.Policy = days => Math.Min(days * 5, 50);
        Console.WriteLine($"Reduced fine: {fines.Calculate(12)}");

        // В C# нет обобщённых лямбд; generic-метод решает ту же задачу.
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
