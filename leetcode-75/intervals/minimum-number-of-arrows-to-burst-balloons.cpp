#include <vector>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: Minimum Number of Arrows to Burst Balloons (LC 452)
 *
 * 1. Greedy End-Coordinate Sort (`a[1] < b[1]`):
 *    - Sorts `points` in ascending order by right endpoint (`x_end`) so the balloon that
 *      ends earliest is always processed first.
 *    - Firing an arrow at the earliest `x_end` maximizes overlap with subsequent balloons
 *      while guaranteeing no earlier-ending balloon is missed.
 *
 * 2. Initial Arrow & Sweep Boundary Setup:
 *    - Initializes `arrows = 1` for the first arrow fired at `end = points[0][1]`.
 *
 * 3. Linear Overlap Scan (`for (int i = 1; i < balloons; ++i)`):
 *    - Because `points` is sorted by `x_end`, `end <= points[i][1]` holds for every subsequent
 *      balloon; therefore, the current arrow bursts balloon `i` whenever `points[i][0] <= end`.
 *    - Disjoint Balloon (`points[i][0] > end`): The balloon starts strictly past the active
 *      arrow position; increments `arrows` and updates `end = points[i][1]`.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N log N) — dominated by `std::sort` over N balloon intervals,
 *      followed by a single O(N) linear scan.
 *    - Auxiliary Space: O(1) — sorts in-place using only scalar tracking variables (ignoring
 *      O(log N) introsort recursion stack).
 */
int findMinArrowShots(std::vector<std::vector<int>>& points)
{
    const int balloons = static_cast<int>(points.size());

    std::sort(points.begin(), points.end(),
        [](const auto& a, const auto& b)
        {
            return a[1] < b[1];
        });

    int arrows = 1;
    int end = points[0][1];

    for (int i = 1; i < balloons; ++i)
    {
        if (points[i][0] > end)
        {
            ++arrows;
            end = points[i][1];
        }
    }

    return arrows;
}

// int findMinArrowShots(std::vector<std::vector<int>>& points)
// {
//     const int balloons = static_cast<int>(points.size());
//     int arrows = 0;

//     std::sort(points.begin(), points.end(), [](const auto& a, const auto& b)
//         { 
//             return a[1] < b[1];
//         });

//     int end = points[0][1];

//     for (int i = 1; i < balloons; ++i)
//     {
//         int nextLeft = points[i][0];
//         int nextRight = points[i][1];

//         if (end >= nextLeft && end <= nextRight)
//         {
//             continue;
//         }
//         else
//         {
//             ++arrows;
//             end = nextRight;
//         }
//     }

//     return arrows + 1;
// }