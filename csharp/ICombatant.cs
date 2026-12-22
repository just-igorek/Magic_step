namespace MagicStep;

public interface ICombatant : IComparable<ICombatant>
{
    string CombatAction();
    void Support(BaseUnit target);
}
