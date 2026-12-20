#include <vector>
#include <algorithm>

/*
 * Performance & Algorithmic Comparison: Initial Code vs. Optimized Implementation (LC 1431)
 *
 * 1. Branchless Boolean Assignment vs. Conditional Branching:
 *    - Initial: Evaluated `if (total >= maxCandies)` on every iteration to conditionally
 *      write `true` into a pre-zeroed `std::vector<bool>`, incurring conditional jump/branch
 *      overhead inside the loop.
 *    - Optimized: Assigns the boolean comparison predicate directly (`result[i] = (candies[i] >= threshold)`),
 *      allowing the compiler to emit a branchless `setge`/`cmp` instruction sequence with no
 *      branch misprediction risk.
 *
 * 2. Loop-Invariant Threshold Hoisting & Overflow Avoidance:
 *    - Initial: Recomputed `int total = candies[i] + extraCandies` on each iteration and
 *      compared `total >= maxCandies`, which can overflow signed 32-bit `int` if `candies[i]`
 *      and `extraCandies` approach INT_MAX.
 *    - Optimized: Hoists `const int threshold = maxCandies - extraCandies` outside the loop as
 *      a single invariant constant, eliminating N additions and preventing signed integer
 *      overflow when `maxCandies >= 1` and `extraCandies >= 1`.
 *
 * 3. Complexity:
 *    - Both implementations share O(N) time complexity (two linear passes: `*std::max_element`
 *      followed by the threshold check) and O(1) auxiliary space beyond the bit-packed
 *      O(N)-bit output `std::vector<bool>`.
 */
std::vector<bool> kidsWithCandies(const std::vector<int>& candies, int extraCandies)
{
    const size_t n = candies.size();
    std::vector<bool> result(n, false);

    const int maxCandies = *std::max_element(candies.begin(), candies.end());
    const int threshold = maxCandies - extraCandies;

    for (size_t i = 0; i < n; ++i)
    {
        result[i] = (candies[i] >= threshold);
    }

    return result;
}

// std::vector<bool> kidsWithCandies(const std::vector<int>& candies, int extraCandies)
// {
//     const size_t n = candies.size();
//     std::vector<bool> result(n, false);

//     int maxCandies = *std::max_element(candies.begin(), candies.end());

//     for (size_t i = 0; i < n; ++i)
//     {
//         int total = candies[i] + extraCandies;

//         if (total >= maxCandies)
//         {
//             result[i] = true;
//         }
//     }

//     return result;
// }