namespace MagicStep;

public sealed class StunStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        target.AddEffect(new Stun());
        return $"{user.Name} оглушает: {target.Name}";
    }

    public bool CanTarget(BaseUnit target, bool isAlly) => !isAlly && target.IsAlive;
    public bool IsUseful(BaseUnit target) => !target.HasEffect("Оглушение");
}
