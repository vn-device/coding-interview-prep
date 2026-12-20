#include <string>

/*
 * Approach & Performance Characteristics: Merge Strings Alternately (LC 1768)
 *
 * 1. Dual-Cursor Two-Pointer Traversal:
 *    - Maintains two independent unsigned indices (`i1`, `i2`) advancing through `word1`
 *      and `word2` inside a single `while (i1 < len1 || i2 < len2)` loop.
 *    - Guarding each append with `if (i1 < len1)` and `if (i2 < len2)` handles unequal
 *      string lengths cleanly within one unified pass, eliminating separate post-loop
 *      tail-copy branches.
 *
 * 2. Zero-Reallocation Output Buffer (`result.reserve(len1 + len2)`):
 *    - Pre-allocates the exact combined output capacity before entering the loop so every
 *      `result += ...` character append executes in O(1) amortized time without mid-loop
 *      heap reallocations or buffer copies.
 *
 * 3. Type & Const Discipline:
 *    - Accepts `word1` and `word2` by `const std::string&` to avoid unnecessary input copies
 *      and types all lengths and cursors as `size_t` to match `std::string::length()`
 *      without signed/unsigned conversion overhead.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N + M) — each character across both inputs is read and written once.
 *    - Auxiliary Space: O(1) — uses only stack-allocated `size_t` scalars beyond the
 *      required O(N + M) output string.
 */
std::string mergeAlternately(const std::string& word1, const std::string& word2)
{
    const size_t len1 = word1.length();
    const size_t len2 = word2.length();
    size_t i1 = 0;
    size_t i2 = 0;

    std::string result;
    result.reserve(len1 + len2);

    while (i1 < len1 || i2 < len2)
    {
        if (i1 < len1)
        {
            result += word1[i1];
            ++i1;
        }

        if (i2 < len2)
        {
            result += word2[i2];
            ++i2;
        }
    }

    return result;
}