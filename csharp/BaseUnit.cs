namespace MagicStep;

/// <summary>Абстрактная боевая единица.</summary>
public abstract class BaseUnit
{
    public const int ReviveWindow = 3; // раундов, пока тело можно воскресить

    private List<Ability> _abilities = [];
    private List<Effect> _effects = [];
    private int _roundsDead;

    protected BaseUnit(uint id, string name, int maxHealth, int x, int y, int range, int moveRange,
                       string specialization, string description)
    {
        Id = id;
        Name = string.IsNullOrWhiteSpace(name) ? "noname" : name;
        MaxHealth = Math.Max(0, maxHealth);
        Health = MaxHealth;
        X = x;
        Y = y;
        IsAlive = maxHealth > 0;
        Range = range;
        MoveRange = moveRange;
        Specialization = specialization;
        Description = description;
    }

    public uint Id { get; }
    public string Name { get; }
    public int MaxHealth { get; }
    public int Health { get; private set; }
    public int X { get; private set; }
    public int Y { get; private set; }
    public bool IsAlive { get; private set; }
    public int Range { get; }
    public int MoveRange { get; }
    public bool HasMoved { get; private set; }
    public bool HasActed { get; private set; }
    public int DamageTaken { get; private set; }
    public bool IsEnemySide { get; set; }
    public string Specialization { get; }
    public string Description { get; }
    public IReadOnlyList<Ability> Abilities => _abilities;
    public IReadOnlyList<Effect> Effects => _effects;

    public abstract string ClassName { get; }
    public abstract string Title { get; }
    public abstract char Symbol { get; }
    public abstract Damage Power { get; }
    public abstract string Attack();

    public virtual string Describe()
        => $"{Title} ({Specialization}): {Description}. HP {MaxHealth}, урон {Power}, " +
           $"радиус {Range}, ход {MoveRange}";

    /// <summary>Глубокая копия: способности и эффекты не разделяются.</summary>
    public BaseUnit Clone()
    {
        var copy = (BaseUnit)MemberwiseClone();
        copy._abilities = _abilities.Select(a => a.Clone()).ToList();
        copy._effects = _effects.Select(e => e.Clone()).ToList();
        return copy;
    }

    protected void AddAbility(string name, int cooldown, IAbilityStrategy strategy)
        => _abilities.Add(new Ability(name, cooldown, strategy));

    public static int Distance(int x1, int y1, int x2, int y2)
        => Math.Abs(x1 - x2) + Math.Abs(y1 - y2);

    public string Strike(BaseUnit target)
    {
        var before = target.Health;
        target.TakeDamage(Power);
        HasActed = true;
        var result = $"{Attack()} → {target.Name}: -{before - target.Health} HP";
        return target.IsAlive ? result : result + " (погиб)";
    }

    public void TakeDamage(int amount) => TakeDamage(new Damage(amount));

    public void TakeDamage(Damage amount)
    {
        foreach (var effect in _effects) amount = effect.Absorb(amount);
        LoseHealth(amount.Amount);
    }

    /// <summary>Потеря здоровья мимо защитных эффектов.</summary>
    public void LoseHealth(int amount)
    {
        if (amount <= 0 || !IsAlive) return;
        var lost = Math.Min(amount, Health);
        Health -= lost;
        DamageTaken += lost;
        if (Health == 0)
        {
            IsAlive = false;
            _roundsDead = 0;
        }
    }

    public void Heal(int amount)
    {
        if (amount > 0 && IsAlive) Health = Math.Min(MaxHealth, Health + amount);
    }

    public void MoveTo(int x, int y)
    {
        if (!IsAlive) return;
        X = x;
        Y = y;
        HasMoved = true;
    }

    public bool CanMove(int x, int y)
        => IsAlive && !IsStunned && !HasMoved && Distance(X, Y, x, y) <= MoveRange;

    public bool CanAct => IsAlive && !IsStunned && !HasActed;
    public bool CanReach(BaseUnit target) => Distance(X, Y, target.X, target.Y) <= Range;
    public bool IsStunned => _effects.Any(e => e.BlocksAction);
    public bool CanRevive => !IsAlive && _roundsDead <= ReviveWindow;
    public bool HasEffect(string name) => _effects.Any(e => e.Name == name);

    public string UseAbility(int index, BaseUnit target, bool isAlly)
    {
        if (index < 0 || index >= _abilities.Count)
            throw new InvalidCombatActionException("нет такой способности");
        var result = _abilities[index].Use(this, target, isAlly);
        HasActed = true;
        return result;
    }

    // Одноимённые эффекты не складываются: новый заменяет старый.
    public void AddEffect(Effect effect)
    {
        if (!IsAlive) return;
        _effects.RemoveAll(old => old.Name == effect.Name);
        _effects.Add(effect);
    }

    /// <summary>Воскрешённый получает половину здоровья и действует со следующего раунда.</summary>
    public void Revive()
    {
        if (!CanRevive) throw new InvalidCombatActionException("этого юнита уже нельзя воскресить");
        IsAlive = true;
        Health = Math.Max(1, MaxHealth / 2);
        _roundsDead = 0;
        HasMoved = HasActed = true;
        _effects.Clear();
    }

    public void Skip() => HasMoved = HasActed = true;

    public void StartRound()
    {
        _abilities.ForEach(a => a.Tick());
        HasMoved = HasActed = false;
        if (!IsAlive)
        {
            _roundsDead++;
            return;
        }
        foreach (var effect in _effects)
        {
            effect.OnRoundStart(this);
            if (effect.TicksAt == TickMoment.RoundStart) effect.Tick();
        }
        if (!IsAlive) _effects.Clear();
        _effects.RemoveAll(e => e.IsExpired);
    }

    public void EndTurn(TickMoment moment)
    {
        if (!IsAlive) _effects.Clear();
        foreach (var effect in _effects.Where(e => e.TicksAt == moment)) effect.Tick();
        _effects.RemoveAll(e => e.IsExpired);
    }
}
