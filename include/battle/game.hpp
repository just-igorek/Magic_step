#pragma once
#include <cstdint>
#include <istream>
#include <ostream>

namespace battle
{
// Главное меню и цикл партии.
void RunGame(std::istream& in, std::ostream& out, std::uint32_t seed);
}
