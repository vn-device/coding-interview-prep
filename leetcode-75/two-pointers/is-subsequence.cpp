#include <string>

/*
 * Architectural & Control-Flow Comparison: Original vs. Optimized Implementation
 *
 * 1. State Variable Elimination (`matches` vs. `sRead`):
 *    - Original: Maintained a separate `int matches` counter that incremented in lockstep
 *      with `sRead` whenever `s[sRead] == t[tRead]`.
 *    - Optimized: Eliminates `matches` entirely and checks `sRead == sLen` upon loop exit,
 *      removing a redundant stack/register variable and an extra increment per character match.
 *
 * 2. Fail-Fast Suffix Length Guard:
 *    - Original: Continued scanning `t` until `tRead == tLen` even after the remaining
 *      characters in `t` became fewer than the unmatched characters remaining in `s`.
 *    - Optimized: Evaluates `(sLen - sRead) <= (tLen - tRead)` in the `while` condition,
 *      aborting immediately once a full subsequence match is no longer possible.
 *
 * 3. Unsigned Index Arithmetic (`size_t`) & Control-Flow Simplification:
 *    - Original: Cast `s.length()` and `t.length()` to signed `int` and duplicated `++tRead`
 *      across separate `if` and `else` branches.
 *    - Optimized: Uses native `size_t` returned by `.size()` (safe against underflow because
 *      `sRead < sLen` and `tRead <= tLen` hold across every iteration) and consolidates `++tRead`
 *      into a single unconditional step per iteration.
 */
bool isSubsequence(const std::string& s, const std::string& t)
{
    const size_t sLen = s.size();
    const size_t tLen = t.size();

    size_t sRead = 0;
    size_t tRead = 0;

    // Terminate early if remaining characters in t cannot satisfy remaining characters in s
    while (sRead < sLen && (sLen - sRead) <= (tLen - tRead))
    {
        if (s[sRead] == t[tRead])
        {
            ++sRead;
        }
        ++tRead;
    }

    return sRead == sLen;
}

// bool isSubsequence(const std::string& s, const std::string& t)
// {
//     const int sLen = static_cast<int>(s.length());
//     const int tLen = static_cast<int>(t.length());
//     int sRead = 0;
//     int tRead = 0;
//     int matches = 0;

//     while (sRead < sLen && tRead < tLen)
//     {
//         if (s[sRead] != t[tRead])
//         {
//             ++tRead;
//         }
//         else // if (s[sRead] == t[tRead])
//         {
//             ++matches;
//             ++sRead;
//             ++tRead;
//         }
//     }

//     return matches == sLen;
// }