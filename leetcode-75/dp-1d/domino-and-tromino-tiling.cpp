#include <vector>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: Domino and Tromino Tiling (LC 790)
 *
 * 1. Modulo & Tabulation Table Setup:
 *    - Defines `MOD = 1000000007` ($10^9 + 7$) to keep counts within 32-bit signed range.
 *    - Allocates `std::vector<int> dp(std::max(4, n + 1), 0)` where `dp[i]` stores the
 *      total number of valid tilings for a 2 x i board.
 *
 * 2. Base-Case Seeding (`i = 0..3`):
 *    - `dp[0] = 1`: One empty tiling for a 2 x 0 board.
 *    - `dp[1] = 1`: One vertical domino.
 *    - `dp[2] = 2`: Two vertical dominoes or two horizontal dominoes.
 *    - `dp[3] = 5`: Two vertical/horizontal domino combinations plus two mirrored tromino
 *      pairs and one mixed domino-tromino arrangement.
 *
 * 3. Bottom-Up Recurrence Loop (`for (int i = 4; i <= n; ++i)`):
 *    - Applies the closed-form transition `dp[i] = (2 * dp[i - 1] + dp[i - 3]) % MOD`,
 *      derived by eliminating partial L-tromino overhang states from the coupled system.
 *    - Uses `2LL` to evaluate the intermediate multiplication in 64-bit arithmetic before
 *      reducing modulo `MOD`.
 *
 * 4. Return & Complexity:
 *    - Returns `dp[n]` directly for all valid inputs $n \ge 1$.
 *    - Time Complexity: O(N) — single linear pass from `i = 4` to `n`.
 *    - Auxiliary Space: O(N) — stores the 1D DP tabulation vector of length max(4, N + 1).
 */
int numTilings(int n)
{
    const int MOD = 1000000007;
    std::vector<int> dp(std::max(4, n + 1), 0);

    dp[0] = 1;
    dp[1] = 1;
    dp[2] = 2;
    dp[3] = 5;

    for (int i = 4; i <= n; ++i)
    {
        dp[i] = static_cast<int>((2LL * dp[i - 1] + dp[i - 3]) % MOD);
    }

    return dp[n];
}

// int numTilings(int n)
// {
//     if (n <= 1)
//     {
//         return 1;
//     }
//     else if (n == 2)
//     {
//         return 2;
//     }
//     else if (n == 3)
//     {
//         return 5;
//     }

//     const int MOD = 1e9 + 7;

//     std::vector<int> dp(n + 1, 0);
//     dp[0] = dp[1] = 1;
//     dp[2] = 2;
//     dp[3] = 5;

//     for (int i = 4; i <= n; ++i)
//     {
//         dp[i] = (2 * dp[i - 1] % MOD + dp[i - 3]) % MOD;
//     }

//     return dp[n];
// }