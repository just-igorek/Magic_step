namespace MagicStep;

/// <summary>Игрок вышел из программы (команда q или конец ввода).</summary>
public sealed class QuitGameException : Exception;

public abstract class Player(Squad squad)
{
    public Squad Squad { get; } = squad;
    public abstract void DeploySquad(Battle battle);
    public abstract void TakeTurn(Battle battle);
}
