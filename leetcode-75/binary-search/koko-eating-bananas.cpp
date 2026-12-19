#include <vector>
#include <algorithm>

/*
 * Performance & Portability Comparison: Tweaked Copied Code vs. Optimized Implementation
 *
 * 1. Cross-Platform 64-Bit Accumulator (`long` vs. `long long`):
 *    - Original: Declared `long hours = 0`. While 64-bit on Linux/macOS (LP64), `long` is
 *      only 32 bits wide on 64-bit Windows (LLP64), risking signed integer overflow on
 *      worst-case sums up to 10^13 (10^4 piles * 10^9 bananas at speed 1).
 *    - Optimized: Uses built-in `long long hours = 0`, which the C++ standard requires to
 *      be at least 64 bits wide across all platforms without extra headers.
 *
 * 2. Overflow-Safe Integer Ceiling Division:
 *    - Original: Computed `(pile + mid - 1) / mid`, which can overflow a signed 32-bit `int`
 *      before division if `pile` and `mid` approach INT_MAX.
 *    - Optimized: Uses `1 + (pile - 1) / mid`. Since `pile >= 1` and `mid >= 1`, `pile - 1`
 *      never overflows and avoids intermediate addition near INT_MAX.
 *
 * 3. Early Exit on Slow Candidate Speeds:
 *    - Original: Summed all N piles on every binary search step even after `hours` already
 *      exceeded `h`.
 *    - Optimized: Breaks out of the inner summation loop immediately once `hours > h`,
 *      cutting unnecessary iterations when evaluating slower candidate speeds.
 *
 * 4. Half-Open Convergence (`while (left < right)`):
 *    - Original: Tracked an extra `minHours` variable with `while (left <= right)` and
 *      `right = mid - 1`.
 *    - Optimized: Converges `left` directly onto the minimum valid eating speed via
 *      `while (left < right)` and `right = mid`, removing `minHours` and returning `left`.
 *
 * 5. Complexity:
 *    - Both implementations share O(N log M) worst-case time complexity (where N is the
 *      number of piles and M = max(piles)) and O(1) auxiliary space.
 */
int minEatingSpeed(const std::vector<int>& piles, int h)
{
    int left = 1;
    int right = *std::max_element(piles.begin(), piles.end());

    while (left < right)
    {
        const int mid = left + (right - left) / 2;
        long long hours = 0;

        for (int pile : piles)
        {
            // Overflow-safe integer ceiling division: ceil(pile / mid)
            hours += 1 + (pile - 1) / mid;

            // Early exit once candidate speed mid is confirmed too slow
            if (hours > h)
            {
                break;
            }
        }

        if (hours <= h)
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }

    return left;
}

// int minEatingSpeed(const std::vector<int>& piles, int h)
// {
//     int left = 1;
//     int right = *std::max_element(piles.begin(), piles.end());
//     int minHours = right;

//     while (left <= right)
//     {
//         int mid = left + (right - left) / 2;
//         long hours = 0;

//         for (int pile : piles)
//         {
//             hours += (pile + mid - 1) / mid;
//         }

//         if (hours <= h)
//         {
//             minHours = mid;
//             right = mid - 1;
//         }
//         else
//         {
//             left = mid + 1;
//         }
//     }

//     return minHours;
// }