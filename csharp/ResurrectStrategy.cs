namespace MagicStep;

public sealed class ResurrectStrategy : IAbilityStrategy
{
    public string Apply(BaseUnit user, BaseUnit target)
    {
        target.Revive();
        return $"{user.Name} воскрешает: {target.Name}";
    }

    public bool CanTarget(BaseUnit target, bool isAlly) => isAlly && target.CanRevive;
    public bool IsUseful(BaseUnit target) => true;
}
