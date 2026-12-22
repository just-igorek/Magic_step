namespace MagicStep;

public sealed class Mage : BaseUnit
{
    public Mage(uint id, string name, int hp = 65, int x = 0, int y = 0)
        : base(id, name, hp, x, y, 3, 2, "магия", "наносит большой урон стихией")
        => AddAbility("Яд", 3, new PoisonStrategy());

    public override string ClassName => "Mage";
    public override string Title => "Маг";
    public override char Symbol => 'M';
    public override Damage Power => new(30);
    public override string Attack() => $"{Name} бросает огненный шар";
}
