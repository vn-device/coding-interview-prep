#include <vector>
#include <algorithm>

/*
 * Architectural & Control-Flow Comparison: Original vs. Optimized Implementation
 *
 * 1. Elimination of Duplicate Comparison (`std::min` + `if/else`):
 *    - Original: Evaluated `std::min(height[left], height[right])` to compute the bottleneck
 *      height and then executed a second `if (height[left] < height[right])` branch to decide
 *      which pointer to advance.
 *    - Optimized: Consolidates the comparison into a single ternary evaluation
 *      (`(height[left] < height[right]) ? height[left] : height[right]`), compiling cleanly
 *      to a branchless conditional move (`cmov`) without redundant memory reads.
 *
 * 2. Fast-Skipping Non-Viable Inner Walls:
 *    - Original: Advanced `left` or `right` by exactly one step per iteration, recomputing
 *      `width`, `minHeight`, `minHeight * width`, and `std::max` even when the adjacent inner
 *      wall was shorter than or equal to the previous bottleneck.
 *    - Optimized: Uses inner `while` loops (`height[left] <= minHeight` and
 *      `height[right] <= minHeight`) to skip all consecutive walls that cannot yield a larger
 *      area (since width strictly decreases while height cannot increase), avoiding unnecessary
 *      integer multiplications and branching overhead.
 *
 * 3. Direct Conditional Assignment vs. `std::max`:
 *    - Original: Invoked `std::max(result, minHeight * width)` on every step.
 *    - Optimized: Computes `const int area = minHeight * width;` once and updates `result`
 *      only when `area > result`, keeping register usage minimal and avoiding redundant writes.
 */
int maxArea(const std::vector<int>& height)
{
    int left = 0;
    int right = static_cast<int>(height.size()) - 1;
    int result = 0;

    while (left < right)
    {
        const int width = right - left;
        const int minHeight = (height[left] < height[right]) ? height[left] : height[right];
        const int area = minHeight * width;

        if (area > result)
        {
            result = area;
        }

        // Skip all inner walls that are no taller than the current bottleneck
        while (left < right && height[left] <= minHeight)
        {
            ++left;
        }
        while (left < right && height[right] <= minHeight)
        {
            --right;
        }
    }

    return result;
}

// int maxArea(const std::vector<int> &height)
// {
//     int left = 0;
//     int right = static_cast<int>(height.size()) - 1;
//     int result = 0;

//     while (left < right)
//     {
//         int minHeight = std::min(height[left], height[right]);
//         int width = right - left;
//         result = std::max(result, minHeight * width);

//         if (height[left] < height[right])
//         {
//             ++left;
//         }
//         else // if (height[left] >= height[right])
//         {
//             --right;
//         }
//     }

//     return result;
// }