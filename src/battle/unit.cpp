#include "battle/unit.hpp"

#include <algorithm>
#include <cstdlib>
#include <utility>

namespace battle
{
int Distance(int x1, int y1, int x2, int y2)
{
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}

BaseUnit::BaseUnit(IdType id, std::string_view name, std::int32_t maxHealth,
                   std::int32_t x, std::int32_t y, int range, int moveRange,
                   std::string specialization, std::string description)
    : m_id(id), m_name(name.empty() ? "noname" : name),
      m_health(std::max(0, maxHealth)), m_maxHealth(std::max(0, maxHealth)),
      m_x(x), m_y(y), m_isAlive(maxHealth > 0), m_range(range), m_moveRange(moveRange),
      m_profile{std::move(specialization), std::move(description)} {}

BaseUnit::BaseUnit(const BaseUnit& other)
    : m_id(other.m_id), m_name(other.m_name), m_health(other.m_health),
      m_maxHealth(other.m_maxHealth), m_x(other.m_x), m_y(other.m_y),
      m_isAlive(other.m_isAlive), m_range(other.m_range), m_moveRange(other.m_moveRange),
      m_hasMoved(other.m_hasMoved), m_hasActed(other.m_hasActed),
      m_roundsDead(other.m_roundsDead), m_profile(other.m_profile),
      m_abilities(other.m_abilities), m_damageTaken(other.m_damageTaken),
      m_enemySide(other.m_enemySide)
{
    for (const auto& effect : other.m_effects) m_effects.push_back(effect->Clone());
}

std::string BaseUnit::Describe() const
{
    return GetTitle() + " (" + m_profile.specialization + "): " + m_profile.description +
           ". HP " + std::to_string(m_maxHealth) + ", урон " + std::to_string(GetPower()) +
           ", радиус " + std::to_string(m_range) + ", ход " + std::to_string(m_moveRange);
}

std::string BaseUnit::Strike(BaseUnit& target)
{
    const int before = target.GetHealth();
    target.TakeDamage(Power());
    m_hasActed = true;
    std::string result = Attack() + " → " + target.GetName() + ": -" +
                         std::to_string(before - target.GetHealth()) + " HP";
    if (!target.IsAlive()) result += " (погиб)";
    return result;
}

void BaseUnit::TakeDamage(std::int32_t amount) { TakeDamage(Damage(amount)); }

void BaseUnit::TakeDamage(Damage amount)
{
    for (const auto& effect : m_effects) amount = effect->Absorb(amount);
    LoseHealth(amount.Amount());
}

void BaseUnit::LoseHealth(int amount)
{
    if (amount <= 0 || !m_isAlive) return;
    const int lost = std::min(amount, m_health);
    m_health -= lost;
    m_damageTaken += lost;
    if (m_health == 0)
    {
        m_isAlive = false;
        m_roundsDead = 0;
    }
}

void BaseUnit::Heal(std::int32_t amount)
{
    if (amount > 0 && m_isAlive) m_health = std::min(m_maxHealth, m_health + amount);
}

void BaseUnit::MoveTo(std::int32_t newX, std::int32_t newY)
{
    if (!m_isAlive) return;
    m_x = newX;
    m_y = newY;
    m_hasMoved = true;
}

bool BaseUnit::CanMove(int x, int y) const
{
    return m_isAlive && !IsStunned() && !m_hasMoved &&
           Distance(m_x, m_y, x, y) <= m_moveRange;
}

bool BaseUnit::CanAct() const { return m_isAlive && !IsStunned() && !m_hasActed; }

bool BaseUnit::CanReach(const BaseUnit& target) const
{
    return Distance(m_x, m_y, target.m_x, target.m_y) <= m_range;
}

std::string BaseUnit::UseAbility(std::size_t index, BaseUnit& target, bool isAlly)
{
    if (index >= m_abilities.size()) throw InvalidCombatAction("нет такой способности");
    std::string result = m_abilities[index].Use(*this, target, isAlly);
    m_hasActed = true;
    return result;
}

void BaseUnit::AddAbility(std::string name, int cooldown,
                          std::unique_ptr<IAbilityStrategy> strategy)
{
    m_abilities.emplace_back(std::move(name), cooldown, std::move(strategy));
}

// Одноимённые эффекты не складываются: новый заменяет старый.
void BaseUnit::AddEffect(std::unique_ptr<Effect> effect)
{
    if (!effect || !m_isAlive) return;
    std::erase_if(m_effects, [&](const auto& old) { return old->Name() == effect->Name(); });
    m_effects.push_back(std::move(effect));
}

bool BaseUnit::HasEffect(std::string_view name) const
{
    return std::ranges::any_of(m_effects, [&](const auto& e) { return e->Name() == name; });
}

bool BaseUnit::IsStunned() const
{
    return std::ranges::any_of(m_effects, [](const auto& e) { return e->BlocksAction(); });
}

bool BaseUnit::CanRevive() const { return !m_isAlive && m_roundsDead <= ReviveWindow; }

// Воскрешённый получает половину здоровья и действует со следующего раунда.
void BaseUnit::Revive()
{
    if (!CanRevive()) throw InvalidCombatAction("этого юнита уже нельзя воскресить");
    m_isAlive = true;
    m_health = std::max(1, m_maxHealth / 2);
    m_roundsDead = 0;
    m_hasMoved = m_hasActed = true;
    m_effects.clear();
}

void BaseUnit::Skip() { m_hasMoved = m_hasActed = true; }

void BaseUnit::StartRound()
{
    for (auto& ability : m_abilities) ability.Tick();
    m_hasMoved = m_hasActed = false;
    if (!m_isAlive)
    {
        ++m_roundsDead;
        return;
    }
    for (auto& effect : m_effects)
    {
        effect->OnRoundStart(*this);
        if (effect->TicksAt() == TickMoment::RoundStart) effect->Tick();
    }
    if (!m_isAlive) m_effects.clear();
    std::erase_if(m_effects, [](const auto& effect) { return effect->IsExpired(); });
}

void BaseUnit::EndTurn(TickMoment moment)
{
    if (!m_isAlive) m_effects.clear();
    for (auto& effect : m_effects)
        if (effect->TicksAt() == moment) effect->Tick();
    std::erase_if(m_effects, [](const auto& effect) { return effect->IsExpired(); });
}
}
