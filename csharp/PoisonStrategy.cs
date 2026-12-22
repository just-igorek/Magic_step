namespace MagicStep;

public sealed class PoisonStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        target.AddEffect(new Poison());
        return $"{user.Name} отравляет: {target.Name}";
    }

    public bool CanTarget(BaseUnit target, bool isAlly) => !isAlly && target.IsAlive;
    public bool IsUseful(BaseUnit target) => !target.HasEffect("Яд");
}
