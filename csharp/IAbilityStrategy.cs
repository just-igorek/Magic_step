namespace MagicStep;

public interface IAbilityStrategy
{
    string Apply(BaseUnit user, BaseUnit target);
}
