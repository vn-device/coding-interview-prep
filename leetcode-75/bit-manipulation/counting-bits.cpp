#include <vector>

/*
 * Refactoring Diff Summary: Initial vs. Optimized Implementation (LC 338)
 *
 * 1. Time Complexity Reduction (O(N log N) -> O(N)):
 *    - Initial: Re-ran Brian Kernighan's bit-clearing loop (`while (value)`) independently
 *      for every integer `i` from `1` to `n`, stripping all set bits from scratch each time
 *      (up to floor(log2(i)) + 1 iterations per element).
 *    - Optimized: Eliminates the inner `while` loop entirely by reusing previously computed
 *      results via dynamic programming (`ans[i] = ans[i & (i - 1)] + 1`), doing O(1) work
 *      per index.
 *
 * 2. Structural Recurrence (`i & (i - 1)` State Transition):
 *    - Initial: Repeatedly applied `value &= (value - 1)` to count how many steps it took
 *      to reduce `i` to `0`.
 *    - Optimized: Exploits the fact that a single `i & (i - 1)` operation strips the lowest
 *      set bit and yields a strictly smaller index (`i & (i - 1) < i`) whose exact popcount
 *      is already stored in `ans`.
 *
 * 3. Elimination of Redundant Inner Branching & Temporary State:
 *    - Initial: Allocated local variables (`value`, `ones`) per iteration and evaluated a
 *      redundant guard (`if (value ^ (value - 1))`) that was always true whenever `value != 0`.
 *    - Optimized: Removes both temporary variables and the inner branch, writing directly to
 *      `ans[i]` in a single expression.
 */
std::vector<int> countBits(int n)
{
    std::vector<int> ans(n + 1, 0);

    // Skip i = 0 b/c there are no 1s in binary for decimal value 0
    for (int i = 1; i <= n; ++i)
    {
        ans[i] = ans[i & (i - 1)] + 1;
        
        // int value = i;
        // int ones = 0;

        // while (value)
        // {
        //     if (value ^ (value - 1))
        //     {
        //         ++ones;
        //     }

        //     value &= (value - 1);
        // }

        // ans[i] = ones;
    }

    return ans;
}