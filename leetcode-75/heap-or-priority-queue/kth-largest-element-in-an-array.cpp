#include <vector>
#include <queue>

/*
 * Architectural & Performance Diff: Max-Heap (Size N) vs. Capped Min-Heap (Size k) (LC 215)
 *
 * 1. Heap Ordering & Invariant:
 *    - Max-Heap (`std::priority_queue<int>`): Stores the entire input array and orders elements
 *      descending so `top()` yields the global maximum; requires popping `k - 1` larger elements
 *      to expose the k-th largest element.
 *    - Capped Min-Heap (`std::priority_queue<int, std::vector<int>, std::greater<int>>`): Retains
 *      only the `k` largest elements seen so far and orders them ascending so `top()` directly
 *      holds the smallest of those `k` candidates (the running k-th largest element).
 *
 * 2. Auxiliary Memory Footprint (O(N) vs. O(k)):
 *    - Max-Heap: Allocates dynamic backing storage proportional to the full input length `N`
 *      regardless of how small `k` is.
 *    - Capped Min-Heap: Bounds container capacity strictly at `k` elements, drastically cutting
 *      heap allocations and improving CPU cache locality when `k << N`.
 *
 * 3. Asymptotic Time Complexity (O(N log N) vs. O(N log k)):
 *    - Max-Heap: Performs `N` insertions into a tree of height O(log N) followed by `k - 1`
 *      extractions, yielding O((N + k) log N) total work (or O(N + k log N) if constructed via
 *      iterator-range Floyd heapify).
 *    - Capped Min-Heap: Caps tree height at O(log k) for every push/pop, yielding O(N log k)
 *      worst-case time and skipping heap mutations altogether whenever `value <= minHeap.top()`.
 *
 * 4. Streaming & Online Scalability:
 *    - Max-Heap: Requires buffering all `N` elements before discarding any candidates, making it
 *      unsuitable for unbounded data streams.
 *    - Capped Min-Heap: Processes elements in a single online pass with fixed O(k) memory,
 *      allowing immediate queries of the k-th largest element at any point in a stream.
 */
int findKthLargest(const std::vector<int>& nums, int k)
{
    // Min-heap storing only the k largest elements seen so far;
    // top() is always the k-th largest element.
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    for (int value : nums)
    {
        if (static_cast<int>(minHeap.size()) < k)
        {
            minHeap.push(value);
        }
        else if (value > minHeap.top())
        {
            minHeap.pop();
            minHeap.push(value);
        }
    }

    return minHeap.top();
}

// int findKthLargest(const std::vector<int>& nums, int k)
// {
//     std::priority_queue<int> maxHeap;

//     for (int value : nums)
//     {
//         maxHeap.push(value);
//     }

//     while (k-- > 1)
//     {
//         maxHeap.pop();
//     }

//     return maxHeap.top();
// }