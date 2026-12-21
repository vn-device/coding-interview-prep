#include <string>
#include <algorithm>

/*
 * Algorithm & Performance Characteristics: Reverse Words in a String (LC 151)
 *
 * 1. In-Place Whitespace Compaction (Read/Write State Machine):
 *    - Scans the buffer once with `read` while `write` constructs the normalized string
 *      in place, stripping leading, trailing, and duplicate inter-word spaces.
 *    - Inserts a single `' '` separator before every word after the first (`if (write > 0)`),
 *      preventing trailing spaces without post-loop cleanup, then resizes `s` once via
 *      `s.resize(write)`.
 *
 * 2. Two-Step Double Reversal (`std::reverse`):
 *    - Global Reversal: Reverses the entire compacted string `[0, len)` in place, placing
 *      all words into their final reversed sequence while inverting each word's internal
 *      character order.
 *    - Per-Word Reversal: Scans the single-space-delimited words using `[write, read)` bounds
 *      and calls `std::reverse(s.begin() + write, s.begin() + read)` on each word to restore
 *      its original forward spelling.
 *
 * 3. Complexity:
 *    - Time Complexity: O(N) — each character is visited at most three times (once during
 *      whitespace compaction, once in the global reversal, and once in its per-word reversal).
 *    - Auxiliary Space: O(1) — mutates `s` directly in place using only stack-allocated
 *      scalar indices with zero auxiliary strings or token vectors.
 */
std::string reverseWords(std::string& s)
{
    // Remove extra whitespace first
    int len = static_cast<int>(s.length());
    int read = 0;
    int write = 0;

    while (read < len)
    {
        while (read < len && s[read] == ' ')
        {
            ++read;
        }

        if (read == len)
        {
            break;
        }

        if (write > 0)
        {
            s[write++] = ' ';
        }

        while (read < len && s[read] != ' ')
        {
            s[write++] = s[read++];
        }
    }

    s.resize(write);

    // Reverse entire sequence, then reverse each word
    std::reverse(s.begin(), s.end());
    len = write;
    write = 0;
    read = 0;

    while (read < len)
    {
        while (read < len && s[read] != ' ')
        {
            ++read;
        }

        std::reverse(s.begin() + write, s.begin() + read);
        write = ++read;
    }

    return s;
}