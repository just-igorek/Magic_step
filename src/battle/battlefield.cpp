#include "battle/battlefield.hpp"
#include <stdexcept>

namespace battle
{
Battlefield::Battlefield(std::int32_t width, std::int32_t height)
    : m_width(width), m_height(height)
{
    if (width <= 0 || height <= 0) throw std::invalid_argument("Field dimensions must be positive");
    m_cells = std::make_unique<CellRow[]>(static_cast<std::size_t>(height));
    for (int y = 0; y < height; ++y)
    {
        m_cells[y] = std::make_unique<std::unique_ptr<Cell>[]>(static_cast<std::size_t>(width));
        for (int x = 0; x < width; ++x) m_cells[y][x] = std::make_unique<Cell>(x, y);
    }
}

bool Battlefield::IsValidPosition(std::int32_t x, std::int32_t y) const
{ return x >= 0 && x < m_width && y >= 0 && y < m_height; }

bool Battlefield::IsFree(std::int32_t x, std::int32_t y) const
{ return IsValidPosition(x, y) && m_cells[y][x]->IsEmpty(); }

// Ставит юнита на клетку и сообщает ему координаты.
bool Battlefield::PlaceUnit(const std::shared_ptr<BaseUnit>& unit, std::int32_t x, std::int32_t y)
{
    if (!unit || !IsValidPosition(x, y) || !m_cells[y][x]->SetUnit(unit)) return false;
    unit->MoveTo(x, y);
    return true;
}

bool Battlefield::MoveUnit(BaseUnit& unit, std::int32_t x, std::int32_t y)
{
    if (!IsFree(x, y) || !IsValidPosition(unit.GetX(), unit.GetY())) return false;
    Cell& from = *m_cells[unit.GetY()][unit.GetX()];
    const auto owner = from.GetUnit();
    if (owner.get() != &unit) return false;
    from.RemoveUnit();
    return PlaceUnit(owner, x, y);
}

void Battlefield::RemoveUnit(std::int32_t x, std::int32_t y)
{ if (IsValidPosition(x, y)) m_cells[y][x]->RemoveUnit(); }

Cell& Battlefield::GetCell(std::int32_t x, std::int32_t y) const
{
    if (!IsValidPosition(x, y)) throw std::out_of_range("Position is outside battlefield");
    return *m_cells[y][x];
}

void Battlefield::Print(std::ostream& out) const
{
    out << "   ";
    for (int x = 0; x < m_width; ++x) out << ' ' << static_cast<char>('A' + x) << ' ';
    out << '\n';
    for (int y = 0; y < m_height; ++y)
    {
        out << (y + 1 < 10 ? " " : "") << y + 1 << ' ';
        for (int x = 0; x < m_width; ++x) m_cells[y][x]->Print(out);
        out << '\n';
    }
}
}
