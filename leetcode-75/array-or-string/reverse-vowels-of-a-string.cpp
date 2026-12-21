#include <string>
#include <utility>

/*
 * Approach & Performance Characteristics: Reverse Vowels of a String (LC 345)
 *
 * 1. Unsigned Underflow Guard (`if (s.empty())`):
 *    - Exits immediately when `s` is empty before computing `s.length() - 1`, preventing
 *      unsigned `size_t` wrap-around to `SIZE_MAX` and subsequent out-of-bounds reads.
 *
 * 2. Converging Two-Pointer In-Place Swaps:
 *    - Advances `left` from `0` and decrements `right` from `s.length() - 1` until both
 *      land on vowels, then swaps `s[left]` and `s[right]` directly inside the buffer.
 *    - Guarding the swap with `if (left < right)` avoids redundant self-swaps when the
 *      cursors meet on a central non-vowel or single remaining vowel.
 *
 * 3. Zero-Allocation Vowel Predicate (`isVowel`):
 *    - Evaluates uppercase and lowercase ASCII vowels directly via scalar character
 *      comparisons with zero heap allocations or auxiliary lookup containers.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — each character in `s` is visited at most once across the
 *      converging left and right pointers.
 *    - Auxiliary Space: O(1) — mutates `s` in place using only two stack-allocated
 *      `size_t` cursors.
 */
bool isVowel(char c)
{
    if ((c == 'a' || c == 'A') ||
        (c == 'e' || c == 'E') ||
        (c == 'i' || c == 'I') ||
        (c == 'o' || c == 'O') ||
        (c == 'u' || c == 'U'))
    {
        return true;
    }
    else
    {
        return false;
    }
}

std::string reverseVowels(std::string& s)
{
    if (s.empty())
    {
        return s;
    }
    
    size_t left = 0;
    size_t right = s.length() - 1;

    while (left < right)
    {
        while (left < right && !isVowel(s[left]))
        {
            ++left;
        }

        while (left < right && !isVowel(s[right]))
        {
            --right;
        }

        if (left < right)
        {
            std::swap(s[left], s[right]);
            ++left;
            --right;
        }
    }

    return s;
}