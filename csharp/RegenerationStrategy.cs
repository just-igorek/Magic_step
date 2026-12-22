namespace MagicStep;

public sealed class RegenerationStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        if (!user.IsAlive || !target.IsAlive)
            throw new InvalidCombatActionException("Regeneration requires living units");
        target.Heal(10);
        return $"{user.Name} restores {target.Name}";
    }
}
