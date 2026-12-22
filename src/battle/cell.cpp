#include "battle/cell.hpp"
#include <cctype>

namespace battle
{
Cell::Cell(std::int32_t x, std::int32_t y) : m_x(x), m_y(y) {}

bool Cell::SetUnit(const std::shared_ptr<BaseUnit>& unit)
{
    if (!unit || !IsEmpty()) return false;
    m_unit = unit;
    return true;
}

void Cell::RemoveUnit() { m_unit.reset(); }

// Три символа: ".", буква юнита (строчная — противник), "x" перед буквой — тело.
void Cell::Print(std::ostream& out) const
{
    const auto unit = m_unit.lock();
    if (!unit) { out << " . "; return; }
    char symbol = unit->Symbol();
    if (unit->IsEnemySide())
        symbol = static_cast<char>(std::tolower(static_cast<unsigned char>(symbol)));
    out << (unit->IsAlive() ? ' ' : 'x') << symbol << ' ';
}
}
