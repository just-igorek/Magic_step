#pragma once
#include "cell.hpp"
#include <cstdint>
#include <memory>
#include <ostream>

namespace battle
{
class Battlefield
{
    using CellRow = std::unique_ptr<std::unique_ptr<Cell>[]>;
    std::int32_t m_width{0}, m_height{0};
    std::unique_ptr<CellRow[]> m_cells;
public:
    Battlefield(std::int32_t width, std::int32_t height);
    bool IsValidPosition(std::int32_t x, std::int32_t y) const;
    bool IsFree(std::int32_t x, std::int32_t y) const;
    bool PlaceUnit(const std::shared_ptr<BaseUnit>& unit, std::int32_t x, std::int32_t y);
    bool MoveUnit(BaseUnit& unit, std::int32_t x, std::int32_t y);
    void RemoveUnit(std::int32_t x, std::int32_t y);
    Cell& GetCell(std::int32_t x, std::int32_t y) const;
    std::int32_t GetWidth() const { return m_width; }
    std::int32_t GetHeight() const { return m_height; }
    void Print(std::ostream& out) const;
};
}
