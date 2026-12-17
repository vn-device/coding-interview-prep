#include <vector>
#include <numeric>

/*
 * Performance & Algorithmic Comparison: Original vs. Optimized Implementation
 *
 * 1. Elimination of Redundant Suffix Scans (O(N^2) vs. O(N)):
 *    - Original: Invoked `std::accumulate(nums.begin() + i + 1, nums.end(), 0)` inside
 *      the `for` loop, rescanning the entire remaining suffix on every iteration. This
 *      performs N(N - 1) / 2 additions in the worst case (O(N^2) time complexity).
 *    - Optimized: Computes `totalSum` once upfront via a single `std::accumulate` pass
 *      and derives `rightSum = totalSum - leftSum - nums[i]` in O(1) time per index.
 *      This reduces total work to two sequential linear passes (~2N operations, O(N)).
 *
 * 2. Memory & Cache Characteristics:
 *    - Both implementations share O(1) auxiliary space complexity and sequential access
 *      patterns over the contiguous `std::vector<int>` buffer. However, the original
 *      repeatedly re-streams the tail of `nums` through the L1/L2 cache on every step,
 *      whereas the optimized version touches each element at most twice.
 *
 * 3. Integer Overflow Consideration:
 *    - Under LeetCode 724 constraints (N <= 10^4, |nums[i]| <= 1000), prefix/suffix sums
 *      stay within [-10^7, 10^7] and fit comfortably in a 32-bit signed `int`. In general
 *      C++ systems code with unconstrained inputs, widen `totalSum`, `leftSum`, and
 *      `rightSum` to `int64_t` and seed `std::accumulate` with `0LL`.
 */
int pivotIndex(const std::vector<int>& nums)
{
    const int n = static_cast<int>(nums.size());
    const int totalSum = std::accumulate(nums.begin(), nums.end(), 0);
    int leftSum = 0;

    for (int i = 0; i < n; ++i)
    {
        const int rightSum = totalSum - leftSum - nums[i];

        if (leftSum == rightSum)
        {
            return i;
        }

        leftSum += nums[i];
    }

    return -1;
}

// int pivotIndex(const std::vector<int>& nums)
// {
//     const int n = static_cast<int>(nums.size());
//     int runningLeft = 0;

//     for (int i = 0; i < n; ++i)
//     {
//         int runningRight = std::accumulate(nums.begin() + i + 1, nums.end(), 0);
//         if (runningLeft == runningRight)
//         {
//             return i;
//         }

//         runningLeft += nums[i];
//     }

//     return -1;
// }