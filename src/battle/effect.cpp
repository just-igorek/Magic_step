#include "battle/effect.hpp"
#include "battle/unit.hpp"

namespace battle
{
// Яд действует изнутри, поэтому щит его не поглощает.
void Poison::OnRoundStart(BaseUnit& unit) { unit.LoseHealth(m_damage); }

void Regeneration::OnRoundStart(BaseUnit& unit) { unit.Heal(m_heal); }
}
