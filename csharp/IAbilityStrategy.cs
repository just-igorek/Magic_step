namespace MagicStep;

public interface IAbilityStrategy
{
    string Apply(BaseUnit user, BaseUnit target);
    bool CanTarget(BaseUnit target, bool isAlly);
    /// <summary>Подсказка для ИИ: есть ли смысл применять способность к этой цели.</summary>
    bool IsUseful(BaseUnit target);
}
