namespace MagicStep;

public sealed class Archer : BaseUnit
{
    public Archer(uint id, string name, int hp = 75, int x = 0, int y = 0)
        : base(id, name, hp, x, y, 4, 2, "дальний бой", "атакует с большого расстояния")
        => AddAbility("Оглушающая стрела", 3, new StunStrategy());

    public override string ClassName => "Archer";
    public override string Title => "Лучник";
    public override char Symbol => 'A';
    public override Damage Power => new(20);
    public override string Attack() => $"{Name} стреляет из лука";
}
