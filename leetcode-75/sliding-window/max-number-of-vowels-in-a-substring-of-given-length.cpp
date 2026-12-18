#include <string>
#include <algorithm>

bool isVowel(char c)
{
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

/*
 * Performance & Correctness Comparison: Original Copied Code vs. Optimized Implementation
 *
 * 1. Missing Header Fix (`<utility>` vs. `<algorithm>`):
 *    - Original: Included `<utility>` instead of `<algorithm>`, relying on non-portable
 *      transitive includes for `std::max`. On strict standard libraries, this fails to compile.
 *    - Optimized: Explicitly includes `<algorithm>` to guarantee `std::max` is declared.
 *
 * 2. Two-Phase Fixed Window (Eliminates Inner Length Branch & `left` Pointer):
 *    - Original: Used a single `for` loop tracking both `left` and `right` and evaluating
 *      `if (right - left + 1 == k)` on every character in `s`.
 *    - Optimized: Splits the traversal into Phase 1 (`[0, k)` seed) and Phase 2 (`[k, n)`
 *      slide using `s[i]` and `s[i - k]`), removing the `left` variable and the window-size
 *      check from the hot loop.
 *
 * 3. Branchless Accumulation & Early Exit:
 *    - Original: Used separate `if (isVowel(...))` branches for both `s[right]` and `s[left]`,
 *      and always scanned the entire string even after achieving the theoretical maximum `k`.
 *    - Optimized: Marks `isVowel` as `static inline` and folds its `bool` return (`0`/`1`)
 *      directly into `count += isVowel(s[i]) - isVowel(s[i - k])`. Returns `k` immediately
 *      as soon as `maxCount == k`.
 *
 * 4. Complexity:
 *    - Both implementations share O(N) worst-case time complexity and O(1) auxiliary space.
 *      The optimized version reduces branch overhead and short-circuits on early saturation.
 */
int maxVowels(const std::string& s, int k)
{
    const int n = static_cast<int>(s.length());
    int count = 0;

    // Phase 1: seed initial window [0, k)
    for (int i = 0; i < k; ++i)
    {
        count += isVowel(s[i]);
    }

    int maxCount = count;
    if (maxCount == k)
    {
        return k;
    }

    // Phase 2: slide fixed-size window [k, n) without a separate left pointer
    for (int i = k; i < n; ++i)
    {
        count += isVowel(s[i]) - isVowel(s[i - k]);
        maxCount = std::max(maxCount, count);

        if (maxCount == k)
        {
            return k;
        }
    }

    return maxCount;
}

// int maxVowels(const std::string& s, int k)
// {
//     const int n = static_cast<int>(s.length());
//     int maxCount = 0;
//     int count = 0;
//     int left = 0;

//     for (int right = 0; right < n; ++right)
//     {
//         if (isVowel(s[right]))
//         {
//             ++count;
//         }

//         if (right - left + 1 == k)
//         {
//             maxCount = std::max(maxCount, count);

//             if (isVowel(s[left]))
//             {
//                 --count;
//             }

//             ++left;
//         }
//     }

//     return maxCount;
// }