namespace MagicStep;

/// <summary>Главное меню и цикл партии.</summary>
public static class Game
{
    public static void Run(TextReader input, TextWriter output, int seed)
    {
        string ReadLine(string prompt)
        {
            output.Write(prompt);
            output.Flush();
            return input.ReadLine()?.Trim() ?? throw new QuitGameException();
        }

        output.WriteLine("=== Бой отрядов ===");
        try
        {
            while (true)
            {
                var choice = ReadLine("\n1 — собрать отряд, 2 — классы юнитов, 0 — выход: ");
                if (choice is "0" or "q") break;
                if (choice == "2") { ShowClasses(output); continue; }
                if (choice != "1") { output.WriteLine("Неизвестная команда."); continue; }

                var battle = new Battle(input, output, seed++);
                output.WriteLine("\nВ отряде: воин, лучник, маг, медик.");
                battle.DeploySquads();
                battle.Print(output);
                if (ReadLine("Enter — начать бой, q — выход: ") == "q") break;
                while (!battle.IsFinished) battle.PlayRound();
                battle.Print(output);
                output.WriteLine();
                output.Write(battle.Summary());
            }
        }
        catch (QuitGameException)
        {
            output.WriteLine();
        }
        output.WriteLine("До встречи!");
    }

    private static void ShowClasses(TextWriter output)
    {
        output.WriteLine();
        foreach (var unit in Squad.CreateStandard(false).Units)
            output.WriteLine($"{unit.Symbol} — {unit.Describe()}\n    Способности: " +
                             string.Join("; ", unit.Abilities.Select(a => a.Name)));
    }
}
