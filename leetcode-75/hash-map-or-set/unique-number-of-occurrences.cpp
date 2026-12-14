#include <vector>
#include <unordered_map>
#include <unordered_set>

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