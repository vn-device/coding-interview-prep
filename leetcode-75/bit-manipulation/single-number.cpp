#include <vector>

/*
 * Code Flow & Execution Pipeline: Single Number (LC 136)
 *
 * 1. Signature & Accumulator Initialization:
 *    - Accepts `nums` by `const std::vector<int>&` to avoid copying the input container.
 *    - Initializes `search = 0`, leveraging the bitwise XOR identity property (`0 ^ x == x`).
 *
 * 2. Single-Pass XOR Reduction (`for (int value : nums)`):
 *    - Sequentially XORs every element in `nums` into `search` (`search ^= value`).
 *    - Because bitwise XOR is commutative and associative, every duplicate pair cancels out
 *      via self-inverse (`x ^ x == 0`), regardless of ordering in the array.
 *
 * 3. Termination & Result:
 *    - After all pairs cancel to `0`, `search` retains the sole unpaired integer (`0 ^ unique == unique`)
 *      and returns it directly.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — single linear scan over all N elements.
 *    - Auxiliary Space: O(1) — uses a single stack-allocated integer accumulator.
 */
int singleNumber(const std::vector<int>& nums)
{
    int search = 0;

    for (int value : nums)
    {
        search ^= value;
    }

    return search;
}