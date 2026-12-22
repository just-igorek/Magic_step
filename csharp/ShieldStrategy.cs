namespace MagicStep;

public sealed class ShieldStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        target.AddEffect(new Shield());
        return $"{user.Name} прикрывает щитом: {target.Name}";
    }

    public bool CanTarget(BaseUnit target, bool isAlly) => isAlly && target.IsAlive;
    public bool IsUseful(BaseUnit target) => !target.HasEffect("Щит");
}
