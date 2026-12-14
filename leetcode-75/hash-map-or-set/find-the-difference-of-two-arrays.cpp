#include <vector>
#include <unordered_set>
#include <utility>

/*
 * Architectural & Performance Comparison: Initial vs. Optimized Implementation
 *
 * 1. Zero-Copy Buffer Transfer (std::move):
 *    - Initial: `answer.push_back(distinct1)` invokes the std::vector copy constructor,
 *      allocating new heap buffers and copying every integer element into `answer`.
 *    - Optimized: `answer.push_back(std::move(distinct1))` transfers internal heap pointers
 *      in O(1) time without extra allocations or element copies.
 *
 * 2. Range Construction & Bucket Pre-Sizing:
 *    - Initial: Manual element-by-element `insert()` loops can trigger incremental bucket
 *      rehashes as load factors exceed container thresholds.
 *    - Optimized: Range construction `std::unordered_set<int> seen(v.begin(), v.end())`
 *      allows the standard library to estimate element counts up front and minimize rehashes.
 *
 * 3. Output Vector Capacity Reservation:
 *    - Initial: `distinct1` and `distinct2` grow dynamically via geometric reallocations
 *      when arrays have low overlap.
 *    - Optimized: Pre-allocating upper-bound capacity via `distinct1.reserve(seen1.size())`
 *      eliminates intermediate heap reallocations during filtering.
 *
 * 4. Const-Correct Interface Semantics:
 *    - Initial: Non-const lvalue references (`std::vector<int>&`) prevent passing read-only
 *      buffers or temporary rvalue vectors directly.
 *    - Optimized: `const std::vector<int>&` enforces immutability at compile time and binds
 *      to both const lvalues and temporary rvalues.
 *
 * 5. Alternative Stack Bitset Optimization (LC 2215 Bounded Domain):
 *    - Given constraints `1 <= nums.length <= 1000` and `-1000 <= nums[i] <= 1000`,
 *      std::unordered_set nodes can be replaced entirely with two stack-allocated
 *      `std::bitset<2001>` instances (offset by +1000), eliminating all dynamic heap
 *      allocations for set membership lookups while keeping O(N + M) complexity.
 */
std::vector<std::vector<int>> findDifference(const std::vector<int>& nums1, const std::vector<int>& nums2)
{
    std::vector<std::vector<int>> answer;
    answer.reserve(2);

    // Range-construct sets so the container can pre-size buckets up front
    std::unordered_set<int> seen1(nums1.begin(), nums1.end());
    std::unordered_set<int> seen2(nums2.begin(), nums2.end());

    std::vector<int> distinct1;
    distinct1.reserve(seen1.size());
    for (int val : seen1)
    {
        if (seen2.find(val) == seen2.end())
        {
            distinct1.push_back(val);
        }
    }

    std::vector<int> distinct2;
    distinct2.reserve(seen2.size());
    for (int val : seen2)
    {
        if (seen1.find(val) == seen1.end())
        {
            distinct2.push_back(val);
        }
    }

    // Transfer ownership of heap buffers without deep-copying elements
    answer.push_back(std::move(distinct1));
    answer.push_back(std::move(distinct2));

    return answer;
}

// std::vector<std::vector<int>> findDifference(std::vector<int>& nums1, std::vector<int>& nums2)
// {
//     std::vector<std::vector<int>> answer;
//     answer.reserve(2);

//     // Hash each input array's values
//     std::unordered_set<int> seen1;
//     for (int n1 : nums1)
//     {
//         seen1.insert(n1);
//     }

//     std::unordered_set<int> seen2;
//     for (int n2 : nums2)
//     {
//         seen2.insert(n2);
//     }

//     // Check hash table 1 for distinctions against table 2
//     std::vector<int> distinct1;
//     for (int int1 : seen1)
//     {
//         if (seen2.find(int1) == seen2.end())
//         {
//             distinct1.push_back(int1);
//         }
//     }
//     answer.push_back(distinct1);

//     // Check hash table 2 for distinctions against table 1
//     std::vector<int> distinct2;
//     for (int int2 : seen2)
//     {
//         if (seen1.find(int2) == seen1.end())
//         {
//             distinct2.push_back(int2);
//         }
//     }
//     answer.push_back(distinct2);

//     return answer;
// }