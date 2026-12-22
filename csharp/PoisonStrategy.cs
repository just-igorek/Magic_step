namespace MagicStep;

public sealed class PoisonStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        if (!user.IsAlive || !target.IsAlive)
            throw new InvalidCombatActionException("Poison requires living units");
        target.TakeDamage(10);
        return $"{user.Name} applies poison to {target.Name}";
    }
}
