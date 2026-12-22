namespace MagicStep;

public sealed class RegenerationStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        target.Heal(10);
        target.AddEffect(new Regeneration());
        return $"{user.Name} лечит: {target.Name}";
    }

    public bool CanTarget(BaseUnit target, bool isAlly) => isAlly && target.IsAlive;
    public bool IsUseful(BaseUnit target)
        => target.Health < target.MaxHealth && !target.HasEffect("Регенерация");
}
