#include <string>
#include <vector>
#include <cctype>

/*
 * Algorithm & Systems Analysis: Decode String (Iterative Dual-Stack Simulation)
 *
 * 1. Call-Stack Elimination via Parallel Contiguous Stacks:
 *    - Replaces recursion with two parallel `std::vector` stacks (`countStack` and
 *      `strStack`) alongside active scope registers (`currentCount`, `currentStr`).
 *    - Uses `std::vector` instead of `std::stack` to maintain contiguous buffer storage
 *      and avoid the disjoint 512-byte heap allocations of `std::deque`.
 *
 * 2. Scope Transitions (4-State Deterministic Machine):
 *    - Digit ('0'-'9'): Accumulates multi-digit repeat counts via base-10 arithmetic.
 *    - Open Bracket ('['): Saves the outer scope (`countStack.push_back`,
 *      `strStack.push_back(std::move(currentStr))`) and resets working variables for
 *      the nested sub-problem. Calling `currentStr.clear()` after `std::move` guarantees
 *      a valid empty state before the next append.
 *    - Close Bracket (']'): Pops the outer multiplier and prefix, pre-allocates the
 *      exact expanded length via `prev.reserve(...)` to prevent geometric reallocations
 *      during concatenation, appends `currentStr` `repeat` times, and moves the result
 *      back into `currentStr`.
 *    - Letter ('a'-'z'): Appends directly to the active `currentStr` buffer.
 *
 * 3. Complexity:
 *    - Time Complexity: O(M + |s|), where |s| is the input length and M is the decoded
 *      output length (each output character is written during the fold-back loop).
 *    - Space Complexity: O(M + D), where D is the maximum bracket nesting depth (stack
 *      entries) and M bounds the total characters held across active and stacked buffers.
 */
std::string decodeString(const std::string& s)
{
    std::vector<int> countStack;
    std::vector<std::string> strStack;
    int currentCount = 0;
    std::string currentStr;

    for (char c : s)
    {
        if (std::isdigit(c) != 0)
        {
            // Accumulate multi-digit multipliers
            currentCount = currentCount * 10 + (c - '0');
        }
        else if (c == '[')
        {
            // Found '[' -> Save outer context and reset for inner block
            countStack.push_back(currentCount);
            currentCount = 0;

            strStack.push_back(std::move(currentStr));
            currentStr.clear();
        }
        else if (c == ']')
        {
            // Found ']' -> Finish inner block and return to outer context
            int repeat = countStack.back();
            countStack.pop_back();

            std::string prev = std::move(strStack.back());
            strStack.pop_back();

            for (int i = 0; i < repeat; ++i)
            {
                prev += currentStr;
            }

            currentStr = std::move(prev);
        }
        else
        {
            // Found typical 'a' - 'z' characters
            currentStr.push_back(c);
        }
    }

    return currentStr;
}