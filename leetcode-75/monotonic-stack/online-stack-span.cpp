#include <vector>

/*
 * Architectural & Algorithmic Comparison: Backward Scan vs. Monotonic Stack
 *
 * 1. Algorithmic Paradigm & Asymptotic Time Complexity:
 *    - Original (Linear Backward Scan): Appended every price to `m_Prices` and walked
 *      backward from the end on every `next()` call until encountering a strictly greater
 *      price. On strictly non-decreasing inputs (e.g., [1, 2, 3, ..., N]), each call
 *      re-scans all prior elements, degrading to O(N) per call and O(N^2) total time.
 *    - Monotonic Stack (`{price, span}` Compression): Maintains a strictly decreasing
 *      stack of `{price, span}` pairs. When `m_Stack.back().first <= price`, the popped
 *      entry's accumulated span is absorbed into today's span and discarded permanently.
 *      Each element is pushed once and popped at most once across the lifetime of the
 *      object, achieving O(1) amortized time per `next()` call and O(N) total time.
 *
 * 2. Memory Layout & Space Characteristics:
 *    - Original: Stores all N raw `int` values in `m_Prices`, growing strictly linearly
 *      with every `next()` call regardless of price distribution.
 *    - Monotonic Stack: Stores `std::pair<int, int>` (8 bytes per entry), remaining O(N)
 *      in the strictly decreasing worst case, but compressing contiguous lower/equal
 *      price runs into single entries—often keeping peak stack size well below N.
 *
 * 3. Control-Flow & API Construction:
 *    - Original: Separated the `m_Prices.empty()` base case from the general case and
 *      duplicated `m_Prices.push_back(price)` across both branches.
 *    - Monotonic Stack: Unifies both paths by initializing `int span = 1`, running the
 *      `while (!m_Stack.empty() && m_Stack.back().first <= price)` absorption loop, and
 *      calling `m_Stack.emplace_back(price, span)` to construct the pair in place at the
 *      back of the contiguous buffer without a temporary object.
 */
class StockSpanner
{
private:
    // Monotonically strictly decreasing stack of {price, span} pairs
    std::vector<std::pair<int, int>> m_Stack;

public:
    StockSpanner() = default;

    int next(int price)
    {
        int span = 1;

        while (!m_Stack.empty() && m_Stack.back().first <= price)
        {
            span += m_Stack.back().second;
            m_Stack.pop_back();
        }

        m_Stack.emplace_back(price, span);
        return span;
    }
};

// class StockSpanner
// {
// private:
//     std::vector<int> m_Prices;

// public:
//     StockSpanner() = default;

//     int next(int price)
//     {
//         if (m_Prices.empty())
//         {
//             m_Prices.push_back(price);
//             return 1;
//         }
//         else // if (m_Prices.empty() == false)
//         {
//             m_Prices.push_back(price);

//             int span = 0;
//             int idx = static_cast<int>(m_Prices.size()) - 1;

//             while (idx >= 0 && m_Prices[idx] <= price)
//             {
//                 ++span;
//                 --idx;
//             }

//             return span;
//         }
//     }
// };