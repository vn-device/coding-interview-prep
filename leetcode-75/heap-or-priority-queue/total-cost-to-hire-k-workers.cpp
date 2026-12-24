#include <vector>
#include <queue>
#include <climits>
#include <functional>

/*
 * Code Flow & Execution Pipeline: Total Cost to Hire K Workers (LC 2462)
 *
 * 1. Two-Pointer Frontier & Dual Min-Heap Initialization:
 *    - Sets `left = 0` and `right = costs.size() - 1` to bound the unqueued middle region
 *      of `costs`, and initializes `result = 0` as a 64-bit `long long` accumulator.
 *    - Declares two min-heaps (`minLeft` and `minRight`) using `std::greater<int>` to track
 *      the lowest-cost hiring candidates from the front and back windows independently.
 *
 * 2. Hiring Session Loop (`while (k--)`):
 *    - Refill Left & Right Candidate Pools:
 *      - Pushes `costs[left++]` into `minLeft` until `minLeft.size() == candidates` or `left > right`.
 *      - Pushes `costs[right--]` into `minRight` until `minRight.size() == candidates` or `left > right`.
 *      - Guarding both refills with `left <= right` prevents any worker index from being
 *        enqueued into both heaps when windows overlap or exhaust the array.
 *    - Sentinel Extraction & Index Tie-Breaking:
 *      - Reads `minLeft.top()` and `minRight.top()`, falling back to `INT_MAX` if either heap
 *        is empty after all unqueued workers have been consumed.
 *      - Compares `min1 <= min2`: because every index in `minLeft` is strictly smaller than
 *        every index in `minRight`, `<=` breaks equal-cost ties in favor of the lower index
 *        without storing `(cost, index)` pairs.
 *    - Commit Hire:
 *      - Adds the chosen minimum cost (`min1` or `min2`) to `result` and pops that worker
 *        from its respective heap so the next iteration can backfill from the unqueued frontier.
 *
 * 3. Complexity:
 *    - Time Complexity: O((k + candidates) * log(candidates)) — at most min(N, 2 * candidates + k)
 *      heap insertions and exactly k extractions across heaps bounded by size `candidates`.
 *    - Auxiliary Space: O(candidates) — stores at most 2 * candidates elements across both heaps.
 */
long long totalCost(const std::vector<int>& costs, int k, int candidates)
{
    int left = 0;
    int right = static_cast<int>(costs.size()) - 1;
    long long result = 0;

    std::priority_queue<int, std::vector<int>, std::greater<int>> minLeft;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minRight;

    while (k--)
    {
        while (minLeft.size() < candidates && left <= right)
        {
            minLeft.push(costs[left++]);
        }

        while (minRight.size() < candidates && left <= right)
        {
            minRight.push(costs[right--]);
        }

        int min1 = !minLeft.empty() ? minLeft.top() : INT_MAX;
        int min2 = !minRight.empty() ? minRight.top() : INT_MAX;

        if (min1 <= min2)
        {
            result += min1;
            minLeft.pop();
        }
        else
        {
            result += min2;
            minRight.pop();
        }
    }

    return result;
}