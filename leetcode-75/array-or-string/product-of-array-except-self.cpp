#include <vector>

/*
 * Algorithm & Performance Characteristics: Product of Array Except Self (LC 238)
 *
 * 1. Division-Free Prefix & Suffix Decomposition:
 *    - Computes `answer[i]` as the product of all elements strictly to the left of `i`
 *      multiplied by the product of all elements strictly to the right of `i`, avoiding
 *      division entirely (handling zero elements natively without special-case branches).
 *
 * 2. Two-Pass In-Place Output Accumulation:
 *    - Forward Pass (`0` to `n - 1`): Streams the running left-hand `prefix` product
 *      directly into `answer[i]` before multiplying `prefix *= nums[i]`, handling empty
 *      and single-element inputs uniformly inside a single loop.
 *    - Backward Pass (`n - 1` down to `0`): Reuses the scalar accumulator for the running
 *      right-hand suffix product, multiplying `answer[i] *= prefix` in place to combine
 *      left and right products without allocating auxiliary prefix/suffix arrays.
 *
 * 3. Zero-Reallocation Output Buffer (`answer.reserve(n)`):
 *    - Pre-allocates the exact output vector capacity upfront so every `push_back` in the
 *      forward pass runs in O(1) without dynamic heap reallocations.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — two linear passes over `nums` of length N.
 *    - Auxiliary Space: O(1) — uses only stack-allocated scalars (`n`, `prefix`, `i`)
 *      beyond the required O(N) output vector.
 */
std::vector<int> productExceptSelf(const std::vector<int>& nums)
{
    const int n = static_cast<int>(nums.size());

    std::vector<int> answer;
    answer.reserve(n);

    int prefix = 1;

    for (int i = 0; i < n; ++i)
    {
        answer.push_back(prefix);
        prefix *= nums[i];
    }

    prefix = 1;

    for (int i = n - 1; i >= 0; --i)
    {
        answer[i] *= prefix;
        prefix *= nums[i];
    }

    return answer;
}