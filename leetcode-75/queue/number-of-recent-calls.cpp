#include <deque>

/*
 * Performance & Memory Comparison: Original vs. Optimized Implementation
 *
 * 1. Memory Footprint & Cache Density (`std::deque<std::pair<int, int>>` vs. `std::deque<int>`):
 *    - Original: Stored both `left` (`t - 3000`) and `t` inside `std::pair<int, int>` (8 bytes
 *      per queued entry), even though `.first` was never read anywhere in the class. This
 *      doubled memory usage per active timestamp and halved the number of entries fitting in
 *      each L1 cache line and `std::deque` block.
 *    - Optimized: Stores only the raw timestamp `int t` in `std::deque<int>` (4 bytes per
 *      entry), reducing memory footprint by 50% and doubling cache/block density.
 *
 * 2. Object Construction Overhead:
 *    - Original: Invoked `std::make_pair(left, t)` on every `ping(t)` call to construct a
 *      temporary pair before pushing it to the back of the deque.
 *    - Optimized: Calls `m_Calls.push_back(t)` directly with a single scalar integer,
 *      avoiding pair construction overhead.
 *
 * 3. Asymptotic Equivalence:
 *    - Both implementations maintain O(1) amortized time per `ping(t)` call (each timestamp
 *      is pushed once and evicted at most once) and O(W) space complexity, where W is the
 *      peak number of pings within any 3000 ms window (up to 3001 entries for strictly
 *      increasing timestamps).
 */
class RecentCounter
{
private:
    std::deque<int> m_Calls;

public:
    RecentCounter() = default;

    int ping(int t)
    {
        const int minTime = t - 3000;

        // Evict timestamps strictly older than the sliding 3000 ms window
        while (!m_Calls.empty() && m_Calls.front() < minTime)
        {
            m_Calls.pop_front();
        }

        m_Calls.push_back(t);
        return static_cast<int>(m_Calls.size());
    }
};

// class RecentCounter
// {
// private:
//     std::deque<std::pair<int, int>> m_Calls;

// public:
//     RecentCounter() = default;
    
//     int ping(int t)
//     {
//         int left = t - 3000;
//         // Let "int right" = t

//         while (!m_Calls.empty() && m_Calls.front().second < left)
//         {
//             m_Calls.pop_front();
//         }

//         m_Calls.push_back(std::make_pair(left, t));
//         return static_cast<int>(m_Calls.size());
//     }
// };