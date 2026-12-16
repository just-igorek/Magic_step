#pragma once

#include <compare>
#include <ostream>

namespace battle
{
class Damage
{
public:
    constexpr explicit Damage(int amount = 0) noexcept
        : m_amount(amount < 0 ? 0 : amount)
    {
    }

    [[nodiscard]] constexpr int Amount() const noexcept { return m_amount; }

    constexpr Damage& operator+=(Damage other) noexcept
    {
        m_amount += other.m_amount;
        return *this;
    }

    constexpr Damage& operator*=(int multiplier) noexcept
    {
        m_amount *= multiplier;
        if (m_amount < 0) m_amount = 0;
        return *this;
    }

    friend constexpr Damage operator+(Damage left, Damage right) noexcept
    {
        left += right;
        return left;
    }

    friend constexpr Damage operator-(Damage left, Damage right) noexcept
    {
        return Damage(left.m_amount - right.m_amount);
    }

    friend constexpr Damage operator*(Damage value, int multiplier) noexcept
    {
        value *= multiplier;
        return value;
    }

    friend constexpr Damage operator*(int multiplier, Damage value) noexcept
    {
        value *= multiplier;
        return value;
    }

    friend constexpr bool operator==(Damage, Damage) noexcept = default;
    friend constexpr auto operator<=>(Damage, Damage) noexcept = default;

    friend std::ostream& operator<<(std::ostream& stream, Damage value)
    {
        return stream << value.m_amount;
    }

private:
    int m_amount;
};
}
