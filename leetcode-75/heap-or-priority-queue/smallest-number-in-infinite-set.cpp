#include <queue>
#include <unordered_set>

/*
 * Architectural & Performance Diff: Pre-Populated Set vs. Frontier Counter + Heap (LC 2336)
 *
 * 1. State Representation & Unbounded Scalability:
 *    - Initial: Explicitly materialized the range `[1..1000]` upfront inside both `m_MinHeap`
 *      and `m_Seen`, coupling correctness to LeetCode's problem constraint (`num <= 1000`).
 *    - Optimized: Splits state into an implicit, monotonically advancing frontier integer
 *      (`m_Smallest = 1`) representing the untouched infinite suffix `[m_Smallest, inf)` and a
 *      bounded min-heap (`m_MinHeap`) + hash set (`m_Seen`) storing only previously popped
 *      numbers `< m_Smallest` that were explicitly restored via `addBack`.
 *
 * 2. Constructor Time & Memory Overhead (O(K log K) / O(K) -> O(1) / O(1)):
 *    - Initial: Paid O(K log K) heap insertions and O(K) hash-table allocations at construction
 *      time (`K = 1000`), even if only a handful of operations were ever invoked.
 *    - Optimized: Initializes `m_Smallest(1)` in O(1) time and O(1) space, allocating heap and
 *      hash-set capacity lazily and strictly proportional to actual `addBack` churn.
 *
 * 3. `popSmallest()` Execution Path & Container Churn:
 *    - Initial: Always executed an O(log N) heap pop and an O(1) hash erase on every call,
 *      keeping heap height at O(log K) across the entire lifetime of the object.
 *    - Optimized: Pops from `m_MinHeap` only when restored elements `< m_Smallest` exist;
 *      otherwise increments and returns `m_Smallest++` in O(1) time with zero container mutations.
 *
 * 4. `addBack(int num)` Boundary Filtering & Deduplication:
 *    - Initial: Checked only `m_Seen.insert(num).second`, relying on the initial `[1..1000]`
 *      population to reject numbers that had never been popped.
 *    - Optimized: Enforces `num < m_Smallest` first in O(1) before touching `m_Seen`, immediately
 *      ignoring any `num >= m_Smallest` already present in the untouched frontier and avoiding
 *      redundant hash lookups (`m_Seen.insert(num).second` combines lookup + insertion in one probe).
 */
class SmallestInfiniteSet
{
private:
    std::priority_queue<int, std::vector<int>, std::greater<int>> m_MinHeap;
    std::unordered_set<int> m_Seen;
    int m_Smallest;

public:
    SmallestInfiniteSet() : m_Smallest(1)
    {
        // for (int i = 1; i <= 1000; ++i)
        // {
        //     m_MinHeap.push(i);
        //     m_Seen.insert(i);
        // }
    }

    int popSmallest()
    {
        // int smallest = m_MinHeap.top();
        // m_MinHeap.pop();
        // m_Seen.erase(smallest);
        // return smallest;

        if (!m_MinHeap.empty())
        {
            int smallest = m_MinHeap.top();
            m_MinHeap.pop();
            m_Seen.erase(smallest);
            return smallest;
        }

        return m_Smallest++;
    }

    void addBack(int num)
    {
        // if (m_Seen.insert(num).second)
        // {
        //     m_MinHeap.push(num);
        // }

        // Only track numbers strictly below the untouched frontier [m_Smallest, inf)
        if (num < m_Smallest && m_Seen.insert(num).second)
        {
            m_MinHeap.push(num);
        }
    }
};