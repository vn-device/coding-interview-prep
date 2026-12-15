#include <vector>
#include <algorithm>

/*
 * Algorithm & Systems Analysis: Max Number of K-Sum Pairs (Sorting + Two Pointers)
 *
 * 1. Approach & Complexity:
 *    - Sorts `nums` in place (`std::sort`) and converges two boundary pointers (`left`, `right`)
 *      toward the center, greedily pairing elements whose sum equals `k`.
 *    - Time Complexity: O(N log N) dominated by sorting; the subsequent two-pointer scan
 *      runs in O(N) linear time.
 *    - Space Complexity: O(1) auxiliary stack space (O(log N) recursion stack inside
 *      `std::sort` introsort), requiring zero dynamic heap allocations.
 *
 * 2. Signed 32-Bit Integer Overflow Warning (`nums[left] + nums[right]`):
 *    - Under LeetCode 1679 constraints (`1 <= nums[i] <= 10^9`), two maximum elements sum to
 *      2 * 10^9, which fits within a signed 32-bit `int` (max 2,147,483,647).
 *    - However, in general C++ systems code with unconstrained 32-bit signed integers,
 *      `int sum = nums[left] + nums[right]` can trigger signed integer overflow (undefined
 *      behavior). For arbitrary `int` inputs, widen to 64-bit (`static_cast<int64_t>(nums[left]) + nums[right]`)
 *      or rewrite the target check as `nums[left] == k - nums[right]` when `k` and `nums[right]`
 *      cannot underflow.
 */
int maxOperations(std::vector<int>& nums, int k)
{
    std::sort(nums.begin(), nums.end());
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;
    int ops = 0;

    while (left < right)
    {
        int sum = nums[left] + nums[right];

        if (sum == k)
        {
            ++ops;
            ++left;
            --right;
        }
        else if (sum > k)
        {
            --right;
        }
        else // if (sum < k)
        {
            ++left;
        }
    }

    return ops;
}