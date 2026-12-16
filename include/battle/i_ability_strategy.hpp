#pragma once

#include <string>

namespace battle
{
class BaseUnit;

class IAbilityStrategy
{
public:
    virtual ~IAbilityStrategy() noexcept = default;
    virtual std::string Apply(BaseUnit& user, BaseUnit& target) const = 0;
};
}
