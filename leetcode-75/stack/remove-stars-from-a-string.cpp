#include <string>

/*
 * Algorithm & Systems Analysis: Removing Stars From a String (Contiguous LIFO Stack)
 *
 * 1. Contiguous Buffer Stack (`std::string` vs. `std::stack<char>`):
 *    - Uses `std::string` directly as a Last-In, First-Out (LIFO) character stack via
 *      `push_back()` and `pop_back()`, avoiding the disjoint 512-byte heap block
 *      allocations and pointer-map indirection of `std::stack<char>` (backed by `std::deque`),
 *      as well as an O(N) final copy into the return string.
 *    - Pre-allocates `stack.reserve(s.length())` once upfront to prevent geometric buffer
 *      reallocations and preserve contiguous L1 cache locality.
 *
 * 2. Defensive Underflow Guard & Control-Flow Hygiene:
 *    - Consolidates the star-removal branch into `else if (!stack.empty())`, guarding
 *      against undefined behavior if untrusted inputs contain leading/excess '*' characters
 *      without adding nested `if` blocks.
 *
 * 3. Complexity:
 *    - Time Complexity: O(N) single linear pass over `s` (amortized O(1) push/pop per char).
 *    - Space Complexity: O(N) for the contiguous output stack buffer (zero auxiliary containers).
 */
std::string removeStars(const std::string& s)
{
    // Use std::string directly as a contiguous LIFO character stack
    std::string stack;
    stack.reserve(s.length());

    for (char c : s)
    {
        if (c != '*')
        {
            stack.push_back(c);
        }
        else if (!stack.empty()) // && (c == '*')
        {
            stack.pop_back();
        }
    }

    return stack;
}

// std::string removeStars(const std::string &s)
// {
//     std::string result;
//     result.reserve(s.length());

//     for (char c : s)
//     {
//         if (c != '*')
//         {
//             result.push_back(c);
//         }
//         else // if (c == '*')
//         {
//             if (!result.empty())
//             {
//                 result.pop_back();
//             }
//         }
//     }

//     return result;
// }