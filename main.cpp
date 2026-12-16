#include "battle/archer.hpp"
#include "battle/damage.hpp"
#include "battle/healer.hpp"
#include "battle/mage.hpp"
#include "battle/warrior.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <variant>
#include <vector>

using namespace battle;

namespace
{
struct PhysicalAction { Damage damage; };
struct SpellAction { Damage damage; std::string element; };
struct HealingAction { int points; };
using CombatAction = std::variant<PhysicalAction, SpellAction, HealingAction>;

template <typename... Visitors>
struct Overloaded : Visitors...
{
    using Visitors::operator()...;
};
template <typename... Visitors>
Overloaded(Visitors...) -> Overloaded<Visitors...>;

class FineCalculator
{
public:
    explicit FineCalculator(std::function<int(int)> policy)
        : m_policy(std::move(policy)) {}

    void SetPolicy(std::function<int(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] int Calculate(int days) const
    {
        return m_policy ? m_policy(days) : 0;
    }

private:
    std::function<int(int)> m_policy;
};

class UnitCollection
{
public:
    void Add(std::unique_ptr<BaseUnit> unit)
    {
        m_units.push_back(std::move(unit));
    }

    [[nodiscard]] std::size_t CountWounded(int threshold) const
    {
        return static_cast<std::size_t>(std::ranges::count_if(
            m_units, [this, threshold](const auto& unit)
            {
                return unit->GetHealth() < threshold;
            }));
    }

private:
    std::vector<std::unique_ptr<BaseUnit>> m_units;
};
}

int main()
{
    std::cout << "===== LAB 07: C++20 =====\n";

    const std::array<int, 4> baseInitiative{ 8, 12, 5, 10 };
    const std::span<const int> initiativeWindow{ baseInitiative };
    const int initiativeTotal = std::accumulate(
        initiativeWindow.begin(), initiativeWindow.end(), 0);
    std::cout << "Initiative total: " << initiativeTotal << '\n';

    std::vector<std::unique_ptr<BaseUnit>> units;
    units.push_back(std::make_unique<Warrior>(1, "Sentinel", 100, 0, 0));
    units.push_back(std::make_unique<Archer>(2, "Ranger", 75, 1, 0));
    units.push_back(std::make_unique<Mage>(3, "Invoker", 65, 2, 0));
    units.push_back(std::make_unique<Healer>(4, "Medic", 85, 3, 0));

    std::list<std::string> waitingList{ "Ranger", "Sentinel", "Medic" };
    waitingList.sort();
    std::map<std::string, int> unitPower{
        { "Sentinel", 90 }, { "Ranger", 70 }, { "Medic", 45 }
    };
    unitPower["Invoker"] = 95;

    std::ranges::sort(units, [](const auto& left, const auto& right)
    {
        return left->GetName() < right->GetName();
    });
    const auto foundUnit = std::ranges::find_if(
        units, [](const auto& unit) { return unit->GetName().starts_with("Sen"); });
    if (foundUnit != units.end())
        std::cout << "Found unit: " << (*foundUnit)->GetName() << '\n';

    const auto waiting = std::ranges::find(waitingList, std::string{ "Medic" });
    if (waiting != waitingList.end())
        std::cout << "Queue contains Medic\n";

    const auto weakest = std::ranges::min_element(
        unitPower, [](const auto& left, const auto& right)
        {
            return left.second < right.second;
        });
    const auto strongest = std::ranges::max_element(
        unitPower, [](const auto& left, const auto& right)
        {
            return left.second < right.second;
        });
    std::cout << "Weakest: " << weakest->first << ", strongest: "
              << strongest->first << '\n';

    std::vector<int> healthValues;
    std::ranges::transform(units, std::back_inserter(healthValues),
        [](const auto& unit) { return unit->GetHealth(); });

    std::vector<const BaseUnit*> allUnits;
    std::ranges::transform(units, std::back_inserter(allUnits),
        [](const auto& unit) { return unit.get(); });

    std::vector<const BaseUnit*> copiedUnits;
    std::ranges::copy(allUnits, std::back_inserter(copiedUnits));

    std::vector<const BaseUnit*> healthyUnits;
    std::ranges::copy_if(allUnits, std::back_inserter(healthyUnits),
        [](const BaseUnit* unit) { return unit->IsAlive() && unit->GetHealth() > 70; });
    std::cout << "Copied units: " << copiedUnits.size()
              << ", healthy selection: " << healthyUnits.size() << '\n';

    const auto minHp = std::ranges::min_element(healthValues);
    const auto maxHp = std::ranges::max_element(healthValues);
    std::cout << "HP range: " << *minHp << " .. " << *maxHp << '\n';

    std::erase_if(waitingList, [](const std::string& name) { return name == "Ranger"; });
    std::cout << "Queue after removal: " << waitingList.size() << '\n';

    auto activeNames = units
        | std::views::filter([](const auto& unit) { return unit->IsAlive(); })
        | std::views::transform([](const auto& unit) { return unit->GetName(); });
    std::cout << "Active units: ";
    for (const auto& name : activeNames) std::cout << name << ' ';
    std::cout << '\n';

    const bool needsHealing = std::ranges::any_of(
        units, [](const auto& unit) { return unit->GetHealth() < 80; });
    std::cout << "Healing needed: " << std::boolalpha << needsHealing << '\n';

    const std::vector<CombatAction> actions{
        PhysicalAction{ Damage{18} },
        SpellAction{ Damage{30}, "fire" },
        HealingAction{ 20 }
    };
    for (const auto& action : actions)
    {
        std::visit(Overloaded{
            [](const PhysicalAction& value)
            {
                std::cout << "Physical hit: " << value.damage << '\n';
            },
            [](const SpellAction& value)
            {
                std::cout << value.element << " spell: " << value.damage << '\n';
            },
            [](const HealingAction& value)
            {
                std::cout << "Healing: " << value.points << '\n';
            }
        }, action);
    }

    int healthLimit = 70;
    const auto byValue = [healthLimit](const auto& unit)
    {
        return unit->GetHealth() < healthLimit;
    };
    const auto byReference = [&healthLimit](const auto& unit)
    {
        return unit->GetHealth() < healthLimit;
    };
    healthLimit = 90;
    std::cout << "Capture by value: "
              << std::ranges::count_if(units, byValue)
              << ", by reference: " << std::ranges::count_if(units, byReference)
              << '\n';

    FineCalculator fines{ [](int days) { return days * 10; } };
    std::cout << "Standard fine: " << fines.Calculate(4) << '\n';
    fines.SetPolicy([](int days) { return std::min(days * 5, 50); });
    std::cout << "Reduced fine: " << fines.Calculate(12) << '\n';

    const auto printAll = [](const auto& container)
    {
        for (const auto& item : container) std::cout << item << ' ';
        std::cout << '\n';
    };
    const std::vector<int> damages{ 10, 20, 30 };
    const std::list<std::string> roles{ "tank", "ranged", "support" };
    printAll(damages);
    printAll(roles);

    UnitCollection collection;
    collection.Add(std::make_unique<Warrior>(10, "Guardian", 100, 0, 0));
    collection.Add(std::make_unique<Mage>(11, "Wizard", 60, 1, 0));
    std::cout << "Wounded units (<80 HP): " << collection.CountWounded(80) << '\n';

    return 0;
}
