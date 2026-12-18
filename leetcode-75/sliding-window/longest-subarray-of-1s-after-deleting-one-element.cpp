#include <vector>
#include <algorithm>

/*
 * Performance & Algorithmic Comparison: Copied Code vs. Optimized Implementation
 *
 * 1. Non-Shrinking Window (`if` vs. Inner `while` Loop):
 *    - Original: Used `while (zeroes > 1)` to shrink the window back to validity on every
 *      step and tracked `longest = std::max(longest, right - left)` across every iteration.
 *    - Optimized: Replaces `while` with `if (zeroes > 1)`. Because only the maximum valid
 *      length matters, the window never needs to shrink below its peak width. When invalid,
 *      both `left` and `right` advance together by 1, preserving the best width seen so far.
 *      Removes the inner loop, `longest`, and per-iteration `std::max` calls, returning
 *      `n - left - 1` directly to account for the mandatory single-element deletion.
 *
 * 2. Branchless Binary Zero Counting:
 *    - Original: Evaluated `if (nums[right] == 0)` and `if (nums[left] == 0)` branches to
 *      increment/decrement `zeroes`.
 *    - Optimized: Exploits the binary constraint (`nums[i]` in `{0, 1}`) via `zeroes += 1 - nums[right]`
 *      and `zeroes -= 1 - nums[left]`, replacing conditional branches with integer arithmetic.
 *
 * 3. Complexity:
 *    - Both implementations share O(N) time complexity and O(1) auxiliary space complexity.
 *      The optimized version reduces loop control overhead, removes `longest`/`std::max`
 *      tracking, and avoids branch misprediction penalties on alternating binary inputs.
 */
int longestSubarray(const std::vector<int>& nums)
{
    const int n = static_cast<int>(nums.size());
    int left = 0;
    int zeroes = 0;

    for (int right = 0; right < n; ++right)
    {
        // Branchless count: adds 1 when nums[right] == 0, 0 when nums[right] == 1
        zeroes += 1 - nums[right];

        // Non-shrinking window: advance left by 1 when more than one zero is present
        if (zeroes > 1)
        {
            zeroes -= 1 - nums[left];
            ++left;
        }
    }

    // Final window width is (n - left); subtract 1 for the mandatory element deletion
    return n - left - 1;
}

// int longestSubarray(const std::vector<int>& nums)
// {
//     const int n = static_cast<int>(nums.size());
//     int longest = 0;
//     int left = 0;
//     int zeroes = 0;

//     for (int right = 0; right < n; ++right)
//     {
//         if (nums[right] == 0)
//         {
//             ++zeroes;
//         }

//         while (zeroes > 1)
//         {
//             if (nums[left] == 0)
//             {
//                 --zeroes;
//             }

//             ++left;
//         }

//         longest = std::max(longest, right - left);
//     }

//     return longest;
// }