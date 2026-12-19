#include <vector>
#include <algorithm>

/*
 * Performance & Algorithmic Characteristics: Successful Pairs of Spells and Potions (LC 2300)
 *
 * 1. Time Complexity — O((N + M) log M):
 *    - Sorting `potions` upfront takes O(M log M) time via introsort, establishing a
 *      monotonic ordering so suffix counts can be derived without scanning.
 *    - Each of the N spells performs a lower-bound binary search over the M sorted potions
 *      in O(log M) time, locating the first index `left` where `spells[i] * potions[mid] >= success`
 *      and computing the valid count in O(1) via `m - left`.
 *
 * 2. Space Complexity — O(log M) Auxiliary / O(N) Output:
 *    - Pre-allocates the output vector once via `pairs.reserve(n)`, eliminating dynamic
 *      buffer reallocations during `push_back`.
 *    - Beyond the required output vector, only O(log M) recursion stack space is used
 *      in-place by `std::sort` alongside stack-allocated scalar loop variables.
 *
 * 3. Overflow-Safe 64-Bit Arithmetic & Type Consistency:
 *    - Casts `spells[i]` to `long long` before multiplying by `potions[mid]`, preventing
 *      signed 32-bit `int` overflow on products up to 10^10 while keeping `power` identically
 *      typed (signed 64-bit) to `long long success` across both 32-bit and 64-bit targets.
 *
 * 4. Duplicate-Safe Lower-Bound Convergence:
 *    - Merging `power == success` into the `power >= success` branch (`right = mid - 1`)
 *      ensures `left` always converges to the leftmost qualifying index even when `potions`
 *      contains duplicate strength values.
 */
std::vector<int> successfulPairs(
    const std::vector<int>& spells,
    std::vector<int>& potions,
    long long success)
{
    const int n = static_cast<int>(spells.size());
    const int m = static_cast<int>(potions.size());

    std::vector<int> pairs;
    pairs.reserve(n);

    std::sort(potions.begin(), potions.end());

    for (int i = 0; i < n; ++i)
    {
        int left = 0;
        int right = m - 1;

        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            long long power = static_cast<long long>(spells[i]) * potions[mid];

            if (power >= success)
            {
                right = mid - 1;
            }
            else
            {
                left = mid + 1;
            }
        }

        pairs.push_back(m - left);
    }

    return pairs;
}