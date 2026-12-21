#include <vector>

/*
 * Approach & Performance Characteristics: Can Place Flowers (LC 605)
 *
 * 1. Non-Mutating Greedy Scan (`++i` Step-Skipping):
 *    - Accepts `flowerbed` by `const std::vector<int>&` and avoids modifying the input buffer.
 *    - Whenever a flower is placed at index `i`, increments `i` directly inside the loop body
 *      (advancing by 2 total with the `for` header) so the adjacent `i + 1` slot is skipped
 *      in O(1) without extra state flags.
 *
 * 2. Short-Circuit Boundary Safety:
 *    - Evaluates `(i == 0 || flowerbed[i - 1] == 0)` and `(i == len - 1 || flowerbed[i + 1] == 0)`
 *      via short-circuit logical OR, guaranteeing all neighbor reads stay strictly within
 *      `[0, len - 1]` without sentinel padding or branch-heavy edge handlers.
 *
 * 3. Early-Exit Quota Check (`if (n <= 0)`):
 *    - Terminates immediately on the first iteration where the remaining flower quota `n`
 *      reaches zero (including the trivial `n == 0` case on index `0`), avoiding unnecessary
 *      trailing iterations across the rest of the array.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — single linear pass over `flowerbed` of length N.
 *    - Auxiliary Space: O(1) — uses only stack-allocated scalars (`len`, `i`) with zero
 *      dynamic heap allocations.
 */
bool canPlaceFlowers(const std::vector<int>& flowerbed, int n)
{
    const size_t len = flowerbed.size();

    for (size_t i = 0; i < len; ++i)
    {
        if (flowerbed[i] == 0)
        {
            if ((i == 0 || flowerbed[i - 1] == 0) &&
                (i == len - 1 || flowerbed[i + 1] == 0))
            {
                --n;
                ++i;
            }
        }

        if (n <= 0)
        {
            return true;
        }
    }

    return false;
}