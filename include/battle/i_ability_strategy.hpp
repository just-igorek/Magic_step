#pragma once

#include <memory>
#include <string>

namespace battle
{
class BaseUnit;

class IAbilityStrategy
{
public:
    virtual ~IAbilityStrategy() noexcept = default;
    virtual std::string Apply(BaseUnit& user, BaseUnit& target) const = 0;
    virtual bool CanTarget(const BaseUnit& target, bool isAlly) const = 0;
    // Подсказка для ИИ: есть ли смысл применять способность к этой цели.
    virtual bool IsUseful(const BaseUnit& target) const = 0;
    virtual std::unique_ptr<IAbilityStrategy> Clone() const = 0;
};
}
