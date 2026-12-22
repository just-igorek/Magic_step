#pragma once

#include "damage.hpp"

#include <memory>
#include <string>

namespace battle
{
class BaseUnit;

// Момент, в который уменьшается длительность эффекта.
enum class TickMoment
{
    RoundStart,   // в начале раунда (яд, регенерация)
    OwnTurnEnd,   // после хода своего отряда (оглушение отнимает ровно один ход)
    EnemyTurnEnd  // после хода противника (щит прикрывает от его атак)
};

class Effect
{
public:
    explicit Effect(int duration) : m_duration(duration < 0 ? 0 : duration) {}
    virtual ~Effect() = default;

    virtual std::string Name() const = 0;
    virtual std::unique_ptr<Effect> Clone() const = 0;
    virtual void OnRoundStart(BaseUnit&) {}
    virtual bool BlocksAction() const { return false; }
    virtual Damage Absorb(Damage damage) const { return damage; }
    virtual TickMoment TicksAt() const { return TickMoment::RoundStart; }

    void Tick() { if (m_duration > 0) --m_duration; }
    bool IsExpired() const { return m_duration == 0; }
    int GetDuration() const { return m_duration; }

protected:
    int m_duration;
};

class Poison final : public Effect
{
public:
    explicit Poison(int duration = 3, int damage = 10) : Effect(duration), m_damage(damage) {}
    std::string Name() const override { return "Яд"; }
    std::unique_ptr<Effect> Clone() const override { return std::make_unique<Poison>(*this); }
    void OnRoundStart(BaseUnit& unit) override;

private:
    int m_damage;
};

class Stun final : public Effect
{
public:
    explicit Stun(int duration = 1) : Effect(duration) {}
    std::string Name() const override { return "Оглушение"; }
    std::unique_ptr<Effect> Clone() const override { return std::make_unique<Stun>(*this); }
    bool BlocksAction() const override { return true; }
    TickMoment TicksAt() const override { return TickMoment::OwnTurnEnd; }
};

class Shield final : public Effect
{
public:
    explicit Shield(int duration = 2, int reduction = 10)
        : Effect(duration), m_reduction(reduction) {}
    std::string Name() const override { return "Щит"; }
    std::unique_ptr<Effect> Clone() const override { return std::make_unique<Shield>(*this); }
    Damage Absorb(Damage damage) const override { return damage - Damage(m_reduction); }
    TickMoment TicksAt() const override { return TickMoment::EnemyTurnEnd; }

private:
    int m_reduction;
};

class Regeneration final : public Effect
{
public:
    explicit Regeneration(int duration = 2, int heal = 5) : Effect(duration), m_heal(heal) {}
    std::string Name() const override { return "Регенерация"; }
    std::unique_ptr<Effect> Clone() const override { return std::make_unique<Regeneration>(*this); }
    void OnRoundStart(BaseUnit& unit) override;

private:
    int m_heal;
};
}
