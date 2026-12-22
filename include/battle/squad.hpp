#pragma once
#include "unit.hpp"

#include <cstddef>
#include <memory>
#include <vector>

namespace battle
{
// Отряд: ровно по одному юниту каждого класса. Владеет своими юнитами.
class Squad
{
public:
    static constexpr std::size_t Size = 4;

    explicit Squad(bool enemySide) : m_enemySide(enemySide) {}
    bool Add(std::shared_ptr<BaseUnit> unit);
    bool Contains(const BaseUnit& unit) const;
    bool IsComplete() const { return m_units.size() == Size; }
    bool IsDefeated() const;
    BaseUnit* NearestTo(const BaseUnit& unit) const; // ближайший живой
    void StartRound();
    void EndTurn(TickMoment moment);

    const std::vector<std::shared_ptr<BaseUnit>>& Units() const { return m_units; }
    std::size_t AliveCount() const;
    int DamageTaken() const;

private:
    bool m_enemySide;
    std::vector<std::shared_ptr<BaseUnit>> m_units;
};

// Стандартный состав: воин, лучник, маг, медик.
Squad MakeSquad(bool enemySide);
}
