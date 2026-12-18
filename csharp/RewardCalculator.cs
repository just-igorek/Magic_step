namespace Battle;

internal sealed class RewardCalculator
{
    public Func<int, int> Policy { get; set; }

    public RewardCalculator(Func<int, int> policy) => Policy = policy;

    public int Calculate(int defeatedEnemies) => Policy(defeatedEnemies);
}
