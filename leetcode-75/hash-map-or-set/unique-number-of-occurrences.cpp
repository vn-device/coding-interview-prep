#include <vector>
#include <unordered_map>
#include <unordered_set>

/*
 * Architectural & Performance Comparison: Initial vs. Optimized (std::unordered_set)
 *
 * 1. Elimination of Secondary Heap Vectors:
 *    - Initial: `std::unordered_map<int, std::vector<int>> group` allocates a separate
 *      heap-backed `std::vector<int>` for every distinct frequency count in addition to
 *      the map's own dynamic bucket and node allocations.
 *    - Optimized: `std::unordered_set<int> seenCounts` tracks only whether a frequency
 *      has appeared, eliminating all inner vector allocations and retaining only scalar
 *      integers.
 *
 * 2. Single-Pass Collision Exit vs. Full Bucket Materialization:
 *    - Initial: Materializes every frequency bucket across the entire map before running
 *      a separate third loop to check `iter.second.size() > 1`.
 *    - Optimized: `seenCounts.insert(count).second` detects duplicate occurrence counts
 *      online and returns `false` immediately upon the first collision, skipping the
 *      third pass and avoiding unnecessary work on non-unique inputs.
 *
 * 3. Bucket Pre-Reservation (`reserve()`):
 *    - Initial: Default-constructed `freq` and `group` maps grow dynamically as elements
 *      are inserted, risking incremental bucket rehashes and pointer chasing.
 *    - Optimized: Pre-reserving capacity via `freq.reserve(arr.size())` and
 *      `seenCounts.reserve(freq.size())` minimizes rehash cascades during insertion.
 *
 * 4. Read-Only Structured Bindings (C++17):
 *    - Initial: Mutable iterator references (`auto& iter`) expose internal map entries
 *      to accidental modification and require `.first` / `.second` member lookups.
 *    - Optimized: `const auto& [value, count]` enforces compile-time immutability while
 *      binding key-value pairs cleanly without extra memory overhead.
 */
bool uniqueOccurrences(const std::vector<int>& arr)
{
    std::unordered_map<int, int> freq;
    freq.reserve(arr.size());

    for (int value : arr)
    {
        ++freq[value];
    }

    // Track seen frequency counts; insert().second returns false on duplicate
    std::unordered_set<int> seenCounts;
    seenCounts.reserve(freq.size());

    for (const auto& [value, count] : freq)
    {
        if (!seenCounts.insert(count).second)
        {
            return false;
        }
    }

    return true;
}

// bool uniqueOccurrences(const std::vector<int>& arr)
// {
//     // Find the frequencies of each value
//     std::unordered_map<int, int> freq;
//     for (int value : arr)
//     {
//         ++freq[value];
//     }

//     // Group each value into buckets by their frequency
//     std::unordered_map<int, std::vector<int>> group;
//     for (auto& iter : freq)
//     {
//         group[iter.second].push_back(iter.first);
//     }

//     // Check each frequency bucket size
//     for (auto& iter : group)
//     {
//         if (iter.second.size() > 1)
//         {
//             return false;
//         }
//     }

//     return true;
// }