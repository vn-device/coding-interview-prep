#include <vector>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: House Robber (LC 198 - 1D DP Table)
 *
 * 1. Single-Element Edge Case (`n == 1`):
 *    - Returns `nums[0]` immediately before indexing `dp[1]` to prevent an out-of-bounds
 *      write when only one house exists.
 *
 * 2. 1D Tabulation Array Initialization (`std::vector<int> dp(n, 0)`):
 *    - Defines `dp[i]` as the maximum cash obtainable from the prefix of houses `0..i`.
 *    - Seeds `dp[0] = nums[0]` (only house 0 available) and
 *      `dp[1] = std::max(nums[0], nums[1])` (best choice between the first two adjacent houses).
 *
 * 3. Bottom-Up Transition Loop (`for (int i = 2; i < n; ++i)`):
 *    - Evaluates two mutually exclusive choices at house `i`:
 *      - Skip house `i`: carries forward `dp[i - 1]`.
 *      - Rob house `i`: adds `nums[i]` to the best non-adjacent prefix `dp[i - 2]`.
 *    - Stores the maximum in `dp[i]`.
 *
 * 4. Return & Complexity:
 *    - Returns `dp[n - 1]`, which holds the optimal loot across all N houses.
 *    - Time Complexity: O(N) — populates each of the N states once in a single linear pass.
 *    - Auxiliary Space: O(N) — allocates a 1D tabulation vector of size N.
 */
int rob(const std::vector<int>& nums)
{
    const int n = static_cast<int>(nums.size());

    if (n == 1)
    {
        return nums[0];
    }

    std::vector<int> dp(n, 0);
    dp[0] = nums[0];
    dp[1] = std::max(nums[0], nums[1]);

    for (int i = 2; i < n; ++i)
    {
        dp[i] = std::max(dp[i - 1], nums[i] + dp[i - 2]);
    }

    return dp[n - 1];
}