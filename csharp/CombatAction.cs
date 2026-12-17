namespace Battle;

internal abstract record CombatAction;
internal sealed record PhysicalAction(Damage Damage) : CombatAction;
internal sealed record SpellAction(Damage Damage, string Element) : CombatAction;
internal sealed record HealingAction(int Points) : CombatAction;
