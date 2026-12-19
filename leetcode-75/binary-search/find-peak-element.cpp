#include <vector>

/*
 * Performance & Algorithmic Characteristics: Find Peak Element (LC 162)
 *
 * 1. Logarithmic Time Complexity — O(log N):
 *    - Halves the search interval [left, right] on each iteration by comparing adjacent
 *      elements `nums[mid]` and `nums[mid + 1]`, guaranteeing convergence in at most
 *      floor(log2(N)) + 1 steps without sorting or scanning the entire array.
 *
 * 2. Constant Auxiliary Space — O(1):
 *    - Uses only three stack-allocated 32-bit scalar variables (`left`, `right`, `mid`)
 *      with zero dynamic allocations or recursion stack overhead.
 *
 * 3. Out-of-Bounds & Overflow Safety:
 *    - Strict loop condition `while (left < right)` ensures `mid <= right - 1 <= n - 2`,
 *      so `nums[mid + 1]` is safely in bounds on every iteration without extra boundary
 *      branches.
 *    - Computes `left + (right - left) / 2` to prevent signed 32-bit integer overflow when
 *      indexing large arrays.
 *
 * 4. Monotonic Slope Invariant:
 *    - Because adjacent elements are distinct (`nums[i] != nums[i + 1]`) and out-of-bounds
 *      endpoints act as -infinity, a descending step (`nums[mid] > nums[mid + 1]`) guarantees
 *      a peak in [left, mid] (`right = mid`), while an ascending step (`nums[mid] < nums[mid + 1]`)
 *      guarantees a peak in [mid + 1, right] (`left = mid + 1`). When `left == right`, the
 *      interval collapses onto a valid local peak.
 */
int findPeakElement(const std::vector<int>& nums)
{
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[mid + 1])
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