#pragma once

#include "ability.hpp"
#include "damage.hpp"
#include "effect.hpp"
#include "errors.hpp"
#include "unit_profile.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace battle
{
// Расстояние в шагах по горизонтали и вертикали (манхэттенское).
int Distance(int x1, int y1, int x2, int y2);

class BaseUnit
{
public:
    using IdType = std::uint32_t;
    static constexpr int ReviveWindow = 3; // раундов, пока тело можно воскресить

    BaseUnit(IdType id, std::string_view name, std::int32_t maxHealth,
             std::int32_t x, std::int32_t y, int range, int moveRange,
             std::string specialization, std::string description);
    BaseUnit(const BaseUnit& other);
    BaseUnit& operator=(const BaseUnit&) = delete;
    virtual ~BaseUnit() = default;

    virtual std::string Attack() const = 0;
    virtual std::unique_ptr<BaseUnit> Clone() const = 0;
    virtual std::string GetClassName() const = 0;
    virtual std::string GetTitle() const = 0;
    virtual char Symbol() const = 0;
    virtual std::string Describe() const;

    std::string Strike(BaseUnit& target);
    void TakeDamage(std::int32_t amount);
    void TakeDamage(Damage amount);   // с учётом защитных эффектов
    void LoseHealth(int amount);      // мимо защиты
    void Heal(std::int32_t amount);
    void MoveTo(std::int32_t newX, std::int32_t newY);

    bool CanMove(int x, int y) const;
    bool CanAct() const;
    bool CanReach(const BaseUnit& target) const;
    std::string UseAbility(std::size_t index, BaseUnit& target, bool isAlly);
    void AddEffect(std::unique_ptr<Effect> effect);
    bool HasEffect(std::string_view name) const;
    bool IsStunned() const;
    bool CanRevive() const;
    void Revive();
    void Skip();
    void StartRound();
    void EndTurn(TickMoment moment);

    bool IsAlive() const noexcept { return m_isAlive; }
    IdType GetId() const noexcept { return m_id; }
    const std::string& GetName() const noexcept { return m_name; }
    int GetHealth() const noexcept { return m_health; }
    int GetMaxHealth() const noexcept { return m_maxHealth; }
    int GetX() const noexcept { return m_x; }
    int GetY() const noexcept { return m_y; }
    int GetRange() const noexcept { return m_range; }
    int GetMoveRange() const noexcept { return m_moveRange; }
    int GetPower() const { return Power().Amount(); }
    bool HasMoved() const noexcept { return m_hasMoved; }
    bool HasActed() const noexcept { return m_hasActed; }
    int GetDamageTaken() const noexcept { return m_damageTaken; }
    bool IsEnemySide() const noexcept { return m_enemySide; }
    void SetEnemySide(bool value) noexcept { m_enemySide = value; }
    const UnitProfile& GetProfile() const noexcept { return m_profile; }
    const std::vector<Ability>& GetAbilities() const noexcept { return m_abilities; }
    const std::vector<std::unique_ptr<Effect>>& GetEffects() const noexcept { return m_effects; }

protected:
    virtual Damage Power() const = 0;
    void AddAbility(std::string name, int cooldown, std::unique_ptr<IAbilityStrategy> strategy);

    IdType m_id{0};
    std::string m_name{"noname"};
    std::int32_t m_health{0};
    std::int32_t m_maxHealth{0};
    std::int32_t m_x{0};
    std::int32_t m_y{0};
    bool m_isAlive{false};
    int m_range{1};
    int m_moveRange{1};
    bool m_hasMoved{false};
    bool m_hasActed{false};
    int m_roundsDead{0};

private:
    UnitProfile m_profile;
    std::vector<Ability> m_abilities;
    std::vector<std::unique_ptr<Effect>> m_effects;
    int m_damageTaken{0};
    bool m_enemySide{false};
};
}
