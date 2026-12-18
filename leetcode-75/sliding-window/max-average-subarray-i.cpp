#include <vector>
#include <algorithm>
#include <numeric>

/*
 * Performance & Algorithmic Comparison: Original vs. Optimized Implementation
 *
 * 1. Elimination of Per-Iteration Floating-Point Division:
 *    - Original: Computed `static_cast<double>(windowSum) / k` on every window position
 *      (N - k + 1 floating-point divisions).
 *    - Optimized: Because `k > 0` is constant across the array, maximizing `windowSum / k`
 *      is equivalent to maximizing integer `windowSum`. Defers `static_cast<double>(maxSum) / k`
 *      to a single division at the return statement, keeping the hot loop purely integer-based.
 *
 * 2. Branch Removal in the Steady-State Loop:
 *    - Original: Used a single `for` loop with an `if (left >= k - 1)` check evaluated on
 *      every element of `nums`.
 *    - Optimized: Seeds the initial `[0, k)` window once via `std::accumulate` and runs the
 *      sliding pass from `[k, n)` with no window-size branch inside the loop.
 *
 * 3. Removal of Magic Sentinel Constant (`-10000.0`):
 *    - Original: Initialized `double avg = -10000.0`, coupling correctness to LeetCode 643's
 *      specific value bounds (-10^4 <= nums[i] <= 10^4).
 *    - Optimized: Initializes `int maxSum = windowSum` directly from the first valid window,
 *      remaining accurate across arbitrary `int` ranges without hardcoded lower bounds.
 *
 * 4. Complexity & Overflow Note:
 *    - Both implementations share O(N) time complexity and O(1) auxiliary space complexity.
 *    - Under LeetCode 643 constraints (k <= 10^5, |nums[i]| <= 10^4), sums stay within
 *      [-10^9, 10^9] and fit in a 32-bit signed `int`. In unconstrained systems code, seed
 *      `std::accumulate` with `0LL` and widen `windowSum`/`maxSum` to `int64_t`.
 */
double findMaxAverage(const std::vector<int>& nums, int k)
{
    const int n = static_cast<int>(nums.size());

    // Seed the initial window [0, k) in a single call
    int windowSum = std::accumulate(nums.begin(), nums.begin() + k, 0);
    int maxSum = windowSum;

    // Slide the fixed-size window using integer arithmetic only
    for (int i = k; i < n; ++i)
    {
        windowSum += nums[i] - nums[i - k];

        if (windowSum > maxSum)
        {
            maxSum = windowSum;
        }
    }

    return static_cast<double>(maxSum) / k;
}

// double findMaxAverage(const std::vector<int>& nums, int k)
// {
//     const int n = static_cast<int>(nums.size());
//     double avg = -10000.0;
//     int windowSum = 0;

//     for (int left = 0; left < n; ++left)
//     {
//         windowSum += nums[left];

//         if (left >= k - 1)
//         {
//             double temp = static_cast<double>(windowSum) / k;
//             avg = std::max(avg, temp);
//             windowSum -= nums[left - k + 1];
//         }
//     }

//     return avg;
// }