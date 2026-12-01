#include <string>
#include <algorithm>

//==============================================================================
// LeetCode #424 / NeetCode: Longest Repeating Character Replacement
// Strategy: Dynamic Sliding Window with Direct-Address Frequency Table & Peak Latch
//==============================================================================
/*
    Complexity Analysis:
    - Time Complexity: O(N) where N = s.length().
      - Single linear pass; 'right' advances once per iteration and 'left'
        shifts at most once per iteration without 26-bucket rescans.
    - Auxiliary Space: O(1) strictly stack-resident 26-integer frequency array
      (104 bytes total, zero heap allocations).

    Algorithmic & Hardware Invariants:
    1. Replacement Cost Formula:
       - A window [left, right] is valid iff (right - left + 1) - maxFreq <= k.
    2. Monotonic Peak-Frequency Latching:
       - Decrementing freq[s[left] - 'A'] does not require recomputing maxFreq,
         since a strictly longer valid window can only occur when a future
         character exceeds the historical peak maxFreq.
    3. Direct-Address Uppercase Indexing:
       - Constraints guarantee 'A'..'Z' input, permitting branchless O(1)
         offset indexing via s[i] - 'A'.
*/
int characterReplacement(const std::string& s, int k)
{
    int freq[26] = {0};
    const int len = static_cast<int>(s.length());

    int left = 0;
    int maxFreq = 0;
    int maxLen = 0;

    for (int right = 0; right < len; ++right)
    {
        const int rightIdx = s[right] - 'A';
        ++freq[rightIdx];
        maxFreq = std::max(maxFreq, freq[rightIdx]);

        // Contract left boundary by 1 when edits required exceed budget k
        if ((right - left + 1) - maxFreq > k)
        {
            --freq[s[left] - 'A'];
            ++left;
        }

        maxLen = std::max(maxLen, right - left + 1);
    }

    return maxLen;
}