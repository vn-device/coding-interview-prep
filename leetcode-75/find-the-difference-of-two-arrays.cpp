#include <vector>
#include <unordered_set>
#include <utility>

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