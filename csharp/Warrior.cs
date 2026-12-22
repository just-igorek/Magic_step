namespace MagicStep;

public sealed class Warrior : BaseUnit, ICombatant
{
    public Warrior(uint id, string name, int hp = 100, int x = 0, int y = 0)
        : base(id, name, hp, x, y, 1, 3, "ближний бой", "крепкий боец передовой")
        => AddAbility("Щит", 3, new ShieldStrategy());

    public override string ClassName => "Warrior";
    public override string Title => "Воин";
    public override char Symbol => 'W';
    public override Damage Power => new(25);
    public override string Attack() => $"{Name} бьёт мечом";
    public string CombatAction() => Attack();

    public void Support(BaseUnit target)
    {
        if (!IsAlive || !target.IsAlive)
            throw new InvalidCombatActionException("поддержка возможна только между живыми юнитами");
        target.Heal(5);
    }

    public int CompareTo(ICombatant? other)
        => other is null ? 1 : string.CompareOrdinal(CombatAction(), other.CombatAction());
}
