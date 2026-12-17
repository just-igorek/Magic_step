#pragma once

#include <functional>
#include <utility>

namespace battle
{
class FineCalculator
{
public:
    explicit FineCalculator(std::function<int(int)> policy)
        : m_policy(std::move(policy)) {}

    void SetPolicy(std::function<int(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] int Calculate(int days) const
    {
        return m_policy ? m_policy(days) : 0;
    }

private:
    std::function<int(int)> m_policy;
};
}
