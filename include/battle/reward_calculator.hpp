#pragma once

#include <functional>
#include <utility>

namespace battle
{
class RewardCalculator
{
public:
    explicit RewardCalculator(std::function<int(int)> policy)
        : m_policy(std::move(policy)) {}

    void SetPolicy(std::function<int(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] int Calculate(int defeatedEnemies) const
    {
        return m_policy ? m_policy(defeatedEnemies) : 0;
    }

private:
    std::function<int(int)> m_policy;
};
}
