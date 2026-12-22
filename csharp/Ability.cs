namespace MagicStep;

public sealed class Ability(string name, int cooldown, IAbilityStrategy strategy)
{
    public string Name { get; } = name;
    public int Remaining { get; private set; }
    public bool IsReady => Remaining == 0;
    public IAbilityStrategy Strategy { get; } = strategy;

    public string Use(BaseUnit user, BaseUnit target, bool isAlly)
    {
        if (!IsReady)
            throw new InvalidCombatActionException($"способность на перезарядке (раундов: {Remaining})");
        if (!Strategy.CanTarget(target, isAlly))
            throw new InvalidCombatActionException("эта цель не подходит для способности");
        var result = Strategy.Apply(user, target);
        Remaining = cooldown;
        return result;
    }

    public void Tick() { if (Remaining > 0) Remaining--; }

    // Стратегии не хранят состояния, поэтому их можно разделять между копиями.
    public Ability Clone() => (Ability)MemberwiseClone();
}
