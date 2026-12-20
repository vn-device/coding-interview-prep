#include <string>
#include <numeric>

/*
 * Approach & Performance Characteristics: Greatest Common Divisor of Strings (LC 1071)
 *
 * 1. Concatenation Commutativity Check (`str1 + str2 != str2 + str1`):
 *    - Verifies whether both strings share a common repeating base unit in O(N + M) time.
 *    - If str1 = k1 * X and str2 = k2 * X, concatenating them in either order produces
 *      (k1 + k2) * X. Conversely, if str1 + str2 != str2 + str1, no common divisor exists
 *      and the function returns "" immediately without substring trial loops.
 *
 * 2. Euclidean GCD Length Derivation (`std::gcd(str1.length(), str2.length())`):
 *    - Once a common repeating unit is confirmed, the maximum possible divisor length equals
 *      the greatest common divisor of the two string lengths, computed via C++17 `std::gcd`
 *      in O(log(min(N, M))) time.
 *    - Extracting `str1.substr(0, gcdLen)` returns the exact largest common divisor string
 *      in a single slice.
 *
 * 3. Type & Const Discipline:
 *    - Accepts `str1` and `str2` by `const std::string&` to eliminate unnecessary input copies
 *      and types `gcdLen` as `size_t` to match `std::string::length()` directly.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N + M) — dominated by the concatenation equality comparison and
 *      final prefix extraction, with O(log(min(N, M))) for `std::gcd`.
 *    - Auxiliary Space: O(N + M) — required to materialize the temporary `str1 + str2` and
 *      `str2 + str1` buffers for the commutativity check.
 */
std::string gcdOfStrings(const std::string& str1, const std::string& str2)
{
    if (str1 + str2 != str2 + str1)
    {
        return "";
    }

    size_t gcdLen = std::gcd(str1.length(), str2.length());
    return str1.substr(0, gcdLen);
}