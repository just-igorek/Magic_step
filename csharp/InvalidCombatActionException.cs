namespace Battle;

public sealed class InvalidCombatActionException : Exception
{
    public InvalidCombatActionException(string message) : base(message) { }
}
