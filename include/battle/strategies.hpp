#pragma once

#include "i_ability_strategy.hpp"

namespace battle
{
#define BATTLE_DECLARE_STRATEGY(Type)                                       \
    class Type final : public IAbilityStrategy                              \
    {                                                                       \
    public:                                                                 \
        std::string Apply(BaseUnit& user, BaseUnit& target) const override; \
        bool CanTarget(const BaseUnit& target, bool isAlly) const override; \
        bool IsUseful(const BaseUnit& target) const override;               \
        std::unique_ptr<IAbilityStrategy> Clone() const override            \
        {                                                                   \
            return std::make_unique<Type>(*this);                           \
        }                                                                   \
    }

BATTLE_DECLARE_STRATEGY(PoisonStrategy);
BATTLE_DECLARE_STRATEGY(RegenerationStrategy);
BATTLE_DECLARE_STRATEGY(StunStrategy);
BATTLE_DECLARE_STRATEGY(ShieldStrategy);
BATTLE_DECLARE_STRATEGY(ResurrectStrategy);

#undef BATTLE_DECLARE_STRATEGY
}
