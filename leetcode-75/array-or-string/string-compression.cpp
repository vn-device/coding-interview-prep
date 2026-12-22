#include <vector>
#include <string>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: String Compression (LC 443)
 *
 * 1. Initialization:
 *    - Caches `n = static_cast<int>(chars.size())` and initializes two scalar cursors:
 *      `read` (scans unread input runs) and `write` (tracks the end of the compressed prefix).
 *
 * 2. Outer Run-Length Loop (`while (read < n)`):
 *    - Captures the current group's character `c = chars[read]` and resets `freq = 0`.
 *    - Inner Scan (`while (read < n && chars[read] == c)`): Advances `read` across all
 *      contiguous matching characters while incrementing `freq`.
 *
 * 3. In-Place Group Serialization:
 *    - Emits the group's representative character at `chars[write++] = c`.
 *    - Multi-Character Count Encoding (`if (freq > 1)`):
 *      * Active Path (`std::to_string`): Converts `freq` to decimal text and copies each
 *        character sequentially into `chars[write++]`.
 *      * Commented Alternative (In-Place Modulo/Reverse): Marks `digitStart = write`, peels
 *        off base-10 digits via `freq % 10` / `freq /= 10`, and flips the slice back to
 *        left-to-right order with `std::reverse`.
 *
 * 4. Termination:
 *    - Returns `write` as the exact length of the compressed prefix in `chars` (note:
 *      remove `#include <algorithm>` if keeping the `std::reverse` block commented out).
 */
int compress(std::vector<char>& chars)
{
    const int n = static_cast<int>(chars.size());
    int read = 0;
    int write = 0;

    while (read < n)
    {
        char c = chars[read];
        int freq = 0;

        while (read < n && chars[read] == c)
        {
            ++read;
            ++freq;
        }

        chars[write++] = c;

        if (freq > 1)
        {
            std::string count = std::to_string(freq);

            for (char digit : count)
            {
                chars[write++] = digit;
            }
            
            /* Alternative way to handle digit extractions */
            // const int digitStart = write;

            // while (freq > 0)
            // {
            //     chars[write++] = static_cast<char>('0' + (freq % 10));
            //     freq /= 10;
            // }

            // std::reverse(chars.begin() + digitStart, chars.begin() + write);
        }
    }

    return write;
}