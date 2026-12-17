namespace Battle;

internal sealed class FineCalculator
{
    public Func<int, int> Policy { get; set; }

    public FineCalculator(Func<int, int> policy) => Policy = policy;

    public int Calculate(int days) => Policy(days);
}
