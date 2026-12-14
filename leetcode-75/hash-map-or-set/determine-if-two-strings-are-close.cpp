#include <string>
#include <array>
#include <algorithm>

/*
 * Architectural & Performance Improvements: Reference vs. Refined Implementation
 *
 * 1. Elimination of Heap-Allocated Hash Sets:
 *    - Reference: Instantiated two dynamic `std::unordered_set<char>` containers (`set1`, `set2`)
 *      and inserted characters on every loop iteration, incurring heap allocations, hashing
 *      overhead, and non-contiguous pointer chasing.
 *    - Refined: Derives unique character presence directly from the existing 26-element stack
 *      arrays (`freq1`, `freq2`), reducing auxiliary space to O(1) strictly on the stack.
 *
 * 2. Safe Value Initialization & Overflow Prevention:
 *    - Reference: Used uninitialized `std::array<char, 26>` buffers, introducing undefined
 *      behavior from leftover stack memory and signed 8-bit integer overflow when character
 *      counts exceed 127 (up to 10^5 constraint).
 *    - Refined: Uses value-initialized `std::array<int, 26>{}` buffers, zeroing all 26 slots
 *      at construction and providing 32-bit signed integer headroom against overflow.
 *
 * 3. One-Sided Zero-Presence Simplification (Equal-Length Invariant):
 *    - Because `len1 == len2` and `sum(freq1) == sum(freq2)`, a single-sided check
 *      (`freq1[j] == 0 && freq2[j] != 0`) is mathematically sufficient: if `word2` lacks a
 *      character present in `word1`, another character in `word2` must carry a non-zero
 *      count where `word1` has 0 (or fail the subsequent sorted frequency equality check).
 */
bool closeStrings(const std::string& word1, const std::string& word2)
{
    const int len1 = static_cast<int>(word1.length());
    const int len2 = static_cast<int>(word2.length());

    // Operations 1 and 2 can only work for equal lengths
    if (len1 != len2)
    {
        return false;
    }

    std::array<int, 26> freq1{};
    std::array<int, 26> freq2{};

    for (int i = 0; i < len1; ++i)
    {
        ++freq1[word1[i] - 'a'];
        ++freq2[word2[i] - 'a'];
    }

    // A character must exist in both strings for Operation 1 / 2 to work
    for (int j = 0; j < 26; ++j)
    {
        if (freq1[j] == 0 && freq2[j] != 0)
        {
            return false;
        }
    }
    
    // Sorted frequencies must be equal for Operation 2 to work
    std::sort(freq1.begin(), freq1.end());
    std::sort(freq2.begin(), freq2.end());

    return freq1 == freq2;
}