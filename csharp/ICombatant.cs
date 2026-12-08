namespace Battle;

public interface ICombatant : IComparable<ICombatant>
{
    string CombatAction();
    void Support(BaseUnit target);
}
