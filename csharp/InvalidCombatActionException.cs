namespace MagicStep;

/// <summary>Нарушение правила боя: действие отклоняется и не тратится.</summary>
public sealed class InvalidCombatActionException(string message) : Exception(message);
