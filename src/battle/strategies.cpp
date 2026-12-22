#include "battle/strategies.hpp"
#include "battle/effect.hpp"
#include "battle/unit.hpp"

namespace battle
{
std::string PoisonStrategy::Apply(BaseUnit& user, BaseUnit& target) const
{
    target.AddEffect(std::make_unique<Poison>());
    return user.GetName() + " отравляет: " + target.GetName();
}
bool PoisonStrategy::CanTarget(const BaseUnit& target, bool isAlly) const
{ return !isAlly && target.IsAlive(); }
bool PoisonStrategy::IsUseful(const BaseUnit& target) const { return !target.HasEffect("Яд"); }

std::string RegenerationStrategy::Apply(BaseUnit& user, BaseUnit& target) const
{
    target.Heal(10);
    target.AddEffect(std::make_unique<Regeneration>());
    return user.GetName() + " лечит: " + target.GetName();
}
bool RegenerationStrategy::CanTarget(const BaseUnit& target, bool isAlly) const
{ return isAlly && target.IsAlive(); }
bool RegenerationStrategy::IsUseful(const BaseUnit& target) const
{ return target.GetHealth() < target.GetMaxHealth() && !target.HasEffect("Регенерация"); }

std::string StunStrategy::Apply(BaseUnit& user, BaseUnit& target) const
{
    target.AddEffect(std::make_unique<Stun>());
    return user.GetName() + " оглушает: " + target.GetName();
}
bool StunStrategy::CanTarget(const BaseUnit& target, bool isAlly) const
{ return !isAlly && target.IsAlive(); }
bool StunStrategy::IsUseful(const BaseUnit& target) const { return !target.HasEffect("Оглушение"); }

std::string ShieldStrategy::Apply(BaseUnit& user, BaseUnit& target) const
{
    target.AddEffect(std::make_unique<Shield>());
    return user.GetName() + " прикрывает щитом: " + target.GetName();
}
bool ShieldStrategy::CanTarget(const BaseUnit& target, bool isAlly) const
{ return isAlly && target.IsAlive(); }
bool ShieldStrategy::IsUseful(const BaseUnit& target) const { return !target.HasEffect("Щит"); }

std::string ResurrectStrategy::Apply(BaseUnit& user, BaseUnit& target) const
{
    target.Revive();
    return user.GetName() + " воскрешает: " + target.GetName();
}
bool ResurrectStrategy::CanTarget(const BaseUnit& target, bool isAlly) const
{ return isAlly && target.CanRevive(); }
bool ResurrectStrategy::IsUseful(const BaseUnit&) const { return true; }
}
