/*
 * Performance & Systems Characteristics: Guess Number Higher or Lower (LC 374)
 *
 * 1. Logarithmic Time Complexity — O(log N):
 *    - Halves the remaining search interval [left, n] on every iteration, guaranteeing
 *      termination in at most floor(log2(N)) + 1 calls to `guess()` (at most 31 queries
 *      for N up to 2^31 - 1).
 *
 * 2. Constant Auxiliary Space — O(1):
 *    - Operates strictly on stack-allocated 32-bit scalar variables (`left`, `n`, `pick`,
 *      `truth`) with zero dynamic heap allocations or recursion stack overhead.
 *
 * 3. Overflow-Safe Midpoint Arithmetic:
 *    - Computes `left + (n - left) / 2` instead of `(left + n) / 2`. Because 1 <= left <= n
 *      and n <= INT_MAX, `n - left` remains strictly within [0, INT_MAX - 1], preventing
 *      signed 32-bit integer overflow (UB) when searching upper-bound ranges near 2^31 - 1.
 *
 * 4. Minimal State Footprint:
 *    - Reuses the input parameter `n` directly as the inclusive upper bound rather than
 *      declaring an extra `right` variable, keeping register pressure minimal.
 */
int guessNumber(int n)
{
    int left = 1;

    while (left <= n)
    {
        int pick = left + (n - left) / 2;
        int truth = guess(pick);

        if (truth == -1)
        {
            // pick is higher than it really is
            n = pick - 1;
        }
        else if (truth == 1)
        {
            // pick is lower than it really is
            left = pick + 1;
        }
        else
        {
            // truth == 0 means pick is correct
            return pick;
        }
    }

    return -1;
}