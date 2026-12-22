namespace MagicStep;

public sealed class Healer : BaseUnit, ICombatant
{
    public Healer(uint id, string name, int hp = 85, int x = 0, int y = 0)
        : base(id, name, hp, x, y, 2, 3, "поддержка", "лечит и воскрешает союзников")
    {
        // Порядок важен: ИИ перебирает способности сверху вниз.
        AddAbility("Воскрешение", 4, new ResurrectStrategy());
        AddAbility("Регенерация", 3, new RegenerationStrategy());
    }

    public override string ClassName => "Healer";
    public override string Title => "Медик";
    public override char Symbol => 'H';
    public override Damage Power => new(15);
    public override string Attack() => $"{Name} бьёт посохом";
    public string CombatAction() => Attack();

    public void Support(BaseUnit target)
    {
        if (!IsAlive || !target.IsAlive)
            throw new InvalidCombatActionException("лечить можно только живых");
        target.Heal(15);
    }

    public int CompareTo(ICombatant? other)
        => other is null ? 1 : string.CompareOrdinal(CombatAction(), other.CombatAction());
}
