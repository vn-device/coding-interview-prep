#include <vector>
#include <string>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: Search Suggestions System (LC 1268 - Sort + Two Pointers)
 *
 * 1. Lexicographical Sort:
 *    - Sorts `products` in-place in O(N log N * S) time so that all strings sharing any
 *      given prefix are guaranteed to lie in a single contiguous index range [left, right].
 *
 * 2. Monotonic Two-Pointer Window Narrowing:
 *    - Initializes `left = 0` and `right = n - 1` spanning the entire sorted catalog.
 *    - For each character at index `i` of `searchWord`:
 *      - Advances `left` forward while `products[left]` is either shorter than `i + 1` or
 *        mismatches `searchWord[i]` at position `i`.
 *      - Retreats `right` backward symmetrically while `products[right]` is shorter than
 *        `i + 1` or mismatches `searchWord[i]` at position `i`.
 *      - Because prefixes grow monotonically, `left` only moves right and `right` only
 *        moves left across the entire outer loop (at most N total pointer steps).
 *
 * 3. Top-3 Suggestion Extraction:
 *    - Takes `count = std::min(3, right - left + 1)` elements starting at `left`—which are
 *      guaranteed to be the up to 3 lexicographically smallest matching products—and appends
 *      them to `result`.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N log N * S + L) — dominated by sorting N products of average
 *      length S, followed by O(N + L) two-pointer narrowing over a query of length L.
 *    - Auxiliary Space: O(1) — excluding the output vector and introsort stack.
 */
std::vector<std::vector<std::string>> suggestedProducts(
    std::vector<std::string>& products,
    const std::string& searchWord)
{
    std::sort(products.begin(), products.end());

    const int n = static_cast<int>(products.size());
    const int m = static_cast<int>(searchWord.length());

    std::vector<std::vector<std::string>> result;
    result.reserve(m);

    int left = 0;
    int right = n - 1;

    for (int i = 0; i < m; ++i)
    {
        const char target = searchWord[i];

        while (left <= right && (static_cast<int>(products[left].length()) <= i || products[left][i] != target))
        {
            ++left;
        }

        while (left <= right && (static_cast<int>(products[right].length()) <= i || products[right][i] != target))
        {
            --right;
        }

        std::vector<std::string> matches;
        const int count = std::min(3, right - left + 1);

        for (int k = 0; k < count; ++k)
        {
            matches.push_back(products[left + k]);
        }

        result.push_back(std::move(matches));
    }

    return result;
}

// std::vector<std::vector<std::string>> suggestedProducts(
//         std::vector<std::string>& products,
//         const std::string& searchWord)
// {
//     const int n = static_cast<int>(products.size());

//     std::vector<std::vector<std::string>> result;
//     std::vector<std::string> temp;
//     std::string curr;

//     std::sort(products.begin(), products.end());

//     for (char c : searchWord)
//     {
//         curr += c;
//         temp.clear();

//         for (int i = 0; i < n; ++i)
//         {
//             if (products[i].substr(0, curr.length()) == curr)
//             {
//                 temp.push_back(products[i]);
//             }

//             if (temp.size() == 3)
//             {
//                 break;
//             }
//         }

//         result.push_back(temp);
//     }

//     return result;
// }