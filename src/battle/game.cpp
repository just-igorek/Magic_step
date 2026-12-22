#include "battle/game.hpp"
#include "battle/battle.hpp"

#include <string>

namespace battle
{
namespace
{
std::string ReadLine(std::istream& in, std::ostream& out, const std::string& prompt)
{
    out << prompt << std::flush;
    std::string line;
    if (!std::getline(in, line)) throw QuitGame{};
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
    return line;
}

void ShowClasses(std::ostream& out)
{
    const Squad squad = MakeSquad(false);
    out << '\n';
    for (const auto& unit : squad.Units())
    {
        out << unit->Symbol() << " — " << unit->Describe() << "\n    Способности:";
        for (const auto& ability : unit->GetAbilities()) out << ' ' << ability.GetName() << ';';
        out << '\n';
    }
}
}

void RunGame(std::istream& in, std::ostream& out, std::uint32_t seed)
{
    out << "=== Бой отрядов ===\n";
    try
    {
        while (true)
        {
            const std::string choice = ReadLine(
                in, out, "\n1 — собрать отряд, 2 — классы юнитов, 0 — выход: ");
            if (choice == "0" || choice == "q") break;
            if (choice == "2") { ShowClasses(out); continue; }
            if (choice != "1") { out << "Неизвестная команда.\n"; continue; }

            Battle battle(in, out, seed++);
            out << "\nВ отряде: воин, лучник, маг, медик.\n";
            battle.DeploySquads();
            battle.Print(out);
            if (ReadLine(in, out, "Enter — начать бой, q — выход: ") == "q") break;
            while (!battle.IsFinished()) battle.PlayRound();
            battle.Print(out);
            out << '\n' << battle.Summary();
        }
    }
    catch (const QuitGame&)
    {
        out << '\n';
    }
    out << "До встречи!\n";
}
}
