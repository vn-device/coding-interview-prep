#include <vector>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: Min Cost Climbing Stairs (LC 746)
 *
 * 1. Rolling Suffix-State Initialization:
 *    - Tracks `next1` (minimum cost to reach the top from `i + 1`) and `next2`
 *      (minimum cost to reach the top from `i + 2`), both initialized to `0` since
 *      reaching or stepping past index `n` incurs zero additional cost.
 *
 * 2. Right-to-Left Tabulation Loop (`for (int i = n - 1; i >= 0; --i)`):
 *    - Computes `curr = cost[i] + std::min(next1, next2)`, representing the minimum
 *      total cost to finish the climb starting on step `i`.
 *    - Shifts the 2-step window leftward (`next2 = next1`, `next1 = curr`) for the
 *      preceding step `i - 1`.
 *
 * 3. Starting-Step Selection:
 *    - Returns `std::min(next1, next2)` (corresponding to `dp[0]` and `dp[1]`), since
 *      the climb may begin at either index `0` or index `1`.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — performs a single backward pass across N steps.
 *    - Auxiliary Space: O(1) — uses three stack-allocated integers with zero heap allocation.
 */
int minCostClimbingStairs(const std::vector<int>& cost)
{
    const int n = static_cast<int>(cost.size());
    int next1 = 0;
    int next2 = 0;

    for (int i = n - 1; i >= 0; --i)
    {
        int curr = cost[i] + std::min(next1, next2);
        next2 = next1;
        next1 = curr;
    }

    return std::min(next1, next2);
}

// int minCostClimbingStairs(const std::vector<int>& cost)
// {
//     const int n = static_cast<int>(cost.size());
//     std::vector<int> dp(n + 2, 0);

//     for (int i = n - 1; i >= 0; --i)
//     {
//         dp[i] = cost[i] + std::min(dp[i + 1], dp[i + 2]);
//     }

//     return std::min(dp[0], dp[1]);
// }