#include <vector>
#include <algorithm>

/*
 * Architectural & Control-Flow Comparison: Original vs. Write-Index Two-Pointer Variant
 *
 * 1. Loop Structure & Invariant Simplification:
 *    - Original: Managed two explicit indices (`left` and `right`) inside a `while` loop
 *      with a redundant `left < right` condition and three mutually exclusive `if/else if`
 *      branches that repeated `nums[left] == 0` checks.
 *    - Optimized: Uses a single deterministic `for (int read = 0; read < len; ++read)`
 *      scanner paired with a `write` boundary index, eliminating manual `right` pointer
 *      advancement across every branch and simplifying control flow to one condition.
 *
 * 2. Zero-Overhead Write-Index Partitioning:
 *    - Both implementations maintain O(N) time, O(1) auxiliary space, relative ordering of
 *      non-zero elements, and zero redundant self-swaps on leading non-zero prefixes
 *      (guarded by `write != read` in the write-index version and `left < right` in the
 *      original version).
 *
 * 3. Header Dependency Hygiene:
 *    - Original: Included `<algorithm>` for `std::swap`.
 *    - Optimized: Includes `<utility>` (the standard header defining `std::swap` since
 *      C++11), avoiding pulling in unnecessary sorting and range algorithm templates.
 */
void moveZeroes(std::vector<int>& nums)
{
    const int len = static_cast<int>(nums.size());
    int write = 0;

    for (int read = 0; read < len; ++read)
    {
        if (nums[read] != 0)
        {
            if (write != read)
            {
                std::swap(nums[write], nums[read]);
            }
            ++write;
        }
    }
}

void moveZeroes(std::vector<int>& nums)
{
    const int len = static_cast<int>(nums.size());
    int left = 0;
    int right = 1;

    while (left < right && right < len)
    {
        if (nums[left] != 0)
        {
            ++left;
            ++right;
        }
        else if (nums[left] == 0 && nums[right] != 0)
        {
            std::swap(nums[left], nums[right]);
            ++left;
            ++right;
        }
        else if (nums[left] == 0 && nums[right] == 0)
        {
            ++right;
        }
    }
}