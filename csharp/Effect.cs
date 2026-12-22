namespace MagicStep;

/// <summary>Момент, в который уменьшается длительность эффекта.</summary>
public enum TickMoment
{
    RoundStart,   // в начале раунда (яд, регенерация)
    OwnTurnEnd,   // после хода своего отряда (оглушение отнимает ровно один ход)
    EnemyTurnEnd  // после хода противника (щит прикрывает от его атак)
}

public abstract class Effect(int duration)
{
    public int Duration { get; private set; } = Math.Max(0, duration);
    public abstract string Name { get; }
    public virtual bool BlocksAction => false;
    public virtual TickMoment TicksAt => TickMoment.RoundStart;
    public bool IsExpired => Duration == 0;

    public virtual void OnRoundStart(BaseUnit unit) { }
    public virtual Damage Absorb(Damage damage) => damage;
    public void Tick() { if (Duration > 0) Duration--; }
    public Effect Clone() => (Effect)MemberwiseClone();
}

public sealed class Poison(int duration = 3, int damage = 10) : Effect(duration)
{
    public override string Name => "Яд";
    // Яд действует изнутри, поэтому щит его не поглощает.
    public override void OnRoundStart(BaseUnit unit) => unit.LoseHealth(damage);
}

public sealed class Stun(int duration = 1) : Effect(duration)
{
    public override string Name => "Оглушение";
    public override bool BlocksAction => true;
    public override TickMoment TicksAt => TickMoment.OwnTurnEnd;
}

public sealed class Shield(int duration = 2, int reduction = 10) : Effect(duration)
{
    public override string Name => "Щит";
    public override TickMoment TicksAt => TickMoment.EnemyTurnEnd;
    public override Damage Absorb(Damage damage) => damage - new Damage(reduction);
}

public sealed class Regeneration(int duration = 2, int heal = 5) : Effect(duration)
{
    public override string Name => "Регенерация";
    public override void OnRoundStart(BaseUnit unit) => unit.Heal(heal);
}
