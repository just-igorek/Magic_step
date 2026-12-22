#pragma once

#include "unit.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <ranges>
#include <vector>

namespace battle
{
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
            m_units, [threshold](const auto& unit)
            {
                return unit->GetHealth() < threshold;
            }));
    }

private:
    std::vector<std::unique_ptr<BaseUnit>> m_units;
};
}
