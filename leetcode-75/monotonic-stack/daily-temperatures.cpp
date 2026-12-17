#include <vector>

/*
 * Performance & Micro-Architectural Comparison: Original vs. Optimized Implementation
 *
 * 1. Heap Allocation Overhead (`reserve()`):
 *    - Original: Default-constructed `std::vector<int> indices` without capacity reservation.
 *      On strictly non-increasing inputs (worst case), the vector triggers ~log2(N) geometric
 *      reallocations and element copies as capacity doubles.
 *    - Optimized: Calls `indices.reserve(days)` once upfront, locking allocation to a single
 *      contiguous heap request and preventing mid-loop reallocation spikes.
 *
 * 2. Register Caching vs. Repeated Dereferences:
 *    - Original: Evaluated `indices.back()` three times per popped element (in the `while`
 *      condition, `difference` calculation, and `answer[indices.back()]`), and re-indexed
 *      `temperatures[day]` on every iteration of the inner `while` loop.
 *    - Optimized: Caches `const int currTemp = temperatures[day]` outside the inner loop and
 *      `const int prevDay = indices.back()` once inside the loop, keeping both values in CPU
 *      registers and reducing redundant memory/tail-index lookups.
 *
 * 3. Asymptotic Equivalence:
 *    - Both implementations share identical O(N) time complexity (each day index is pushed
 *      once and popped at most once) and O(N) auxiliary space complexity. The optimizations
 *      strictly reduce constant-factor runtime overhead and allocator churn.
 */
std::vector<int> dailyTemperatures(const std::vector<int>& temperatures)
{
    const int days = static_cast<int>(temperatures.size());
    std::vector<int> answer(days, 0);
    std::vector<int> indices;
    indices.reserve(days);

    for (int day = 0; day < days; ++day)
    {
        const int currTemp = temperatures[day];

        // Maintain a monotonically non-increasing stack of unresolved day indices
        while (!indices.empty() && temperatures[indices.back()] < currTemp)
        {
            const int prevDay = indices.back();
            indices.pop_back();
            answer[prevDay] = day - prevDay;
        }

        indices.push_back(day);
    }

    return answer;
}

// std::vector<int> dailyTemperatures(const std::vector<int>& temperatures)
// {
//     const int days = static_cast<int>(temperatures.size());
//     std::vector<int> answer(days, 0);
//     std::vector<int> indices;

//     for (int day = 0; day < days; ++day)
//     {
//         while (!indices.empty() && temperatures[indices.back()] < temperatures[day])
//         {
//             int difference = day - indices.back();
//             answer[indices.back()] = difference;

//             indices.pop_back();
//         }

//         indices.push_back(day);
//     }

//     return answer;
// }