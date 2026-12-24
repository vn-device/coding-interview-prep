#include <algorithm>
#include <queue>
#include <vector>

/*
 * Code Flow & Execution Pipeline: Maximum Subsequence Score (LC 2542)
 *
 * 1. Pair Construction & Preallocation:
 *    - Preallocates `numPairs` with `reserve(n)` to avoid dynamic reallocations while
 *      zipping each index's multiplier and addend into `(nums2[i], nums1[i])` pairs.
 *
 * 2. Descending Sort on `nums2` (`std::sort(numPairs.rbegin(), numPairs.rend())`):
 *    - Orders all pairs in descending order by `pair.first` (`nums2[i]`).
 *    - Sweeping left-to-right guarantees that at every step, the current `pair.first` is
 *      the minimum `nums2` value among all elements considered so far, decoupling the
 *      min-multiplier constraint from the `nums1` sum maximization.
 *
 * 3. Sliding Top-k `nums1` Window via Min-Heap:
 *    - Accumulates `sum += pair.second` and pushes `pair.second` into `minHeap`
 *      (`std::priority_queue<int, std::vector<int>, std::greater<int>>`).
 *    - Eviction (`if (minHeap.size() > k)`): Pops `minHeap.top()` and subtracts it from
 *      `sum`, discarding the smallest `nums1` value so only the `k` largest `nums1`
 *      candidates seen so far remain active.
 *    - Score Evaluation (`if (minHeap.size() == k)`): Once `k` elements are held, computes
 *      `sum * pair.first` (promoted to 64-bit `long long` via `sum`) and updates `result`.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N log N) — dominated by sorting N pairs, followed by at most N
 *      heap push/pop operations of O(log k) each.
 *    - Auxiliary Space: O(N) — stores the paired vector of size N and a min-heap capped
 *      at size k.
 */
long long maxScore(const std::vector<int>& nums1, const std::vector<int>& nums2, int k)
{
    const int n = static_cast<int>(nums1.size());

    // Create array of nums2 and nums1 pairs
    std::vector<std::pair<int, int>> numPairs;
    numPairs.reserve(n);

    for (int i = 0; i < n; ++i)
    {
        numPairs.push_back({nums2[i], nums1[i]});
    }

    // Reverse sort pairs array
    std::sort(numPairs.rbegin(), numPairs.rend());

    // Using min heap to find max score
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    long long result = 0;
    long long sum = 0;

    for (auto &pair : numPairs)
    {
        sum += pair.second;
        minHeap.push(pair.second);

        if (minHeap.size() > k)
        {
            int least = minHeap.top();
            sum -= least;
            minHeap.pop();
        }
        if (minHeap.size() == k)
        {
            result = std::max(result, sum * pair.first);
        }
    }

    return result;
}