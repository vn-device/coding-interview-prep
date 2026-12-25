#include <vector>
#include <algorithm>

/*
 * Code Flow & Execution Pipeline: Non-overlapping Intervals (LC 435)
 *
 * 1. Greedy End-Time Sort (`a[1] < b[1]`):
 *    - Sorts `intervals` in ascending order by end coordinate so the interval that
 *      finishes earliest is always evaluated first, preserving the widest possible
 *      open range for subsequent intervals.
 *
 * 2. Active Boundary & Removal Counter Initialization:
 *    - Initializes `erases = 0` and anchors `right = intervals[0][1]` as the end boundary
 *      of the first kept interval.
 *
 * 3. Linear Overlap Scan (`for (int i = 1; i < n; ++i)`):
 *    - Overlap Case (`right > newLeft`): The current interval starts strictly before the
 *      last kept interval ends. Because `intervals` is sorted by end time (`right <= newRight`),
 *      discarding the current interval (`++erases`) is guaranteed optimal and leaves `right`
 *      unchanged.
 *    - Non-Overlap Case (`right <= newLeft`): Touching or disjoint intervals do not overlap;
 *      accepts the current interval and advances the active end boundary (`right = newRight`).
 *
 * 4. Complexity:
 *    - Time Complexity: O(N log N) — dominated by `std::sort` over N intervals, followed
 *      by a single O(N) linear scan.
 *    - Auxiliary Space: O(1) — sorts in-place using only scalar tracking variables (ignoring
 *      O(log N) introsort recursion stack).
 */
int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals)
{
    const int n = static_cast<int>(intervals.size());
    std::sort(intervals.begin(), intervals.end(),
        [](const auto& a, const auto& b)
        {
            return a[1] < b[1];
        });

    int erases = 0;
    int right = intervals[0][1];

    for (int i = 1; i < n; ++i)
    {
        int newLeft = intervals[i][0];
        int newRight = intervals[i][1];

        if (right > newLeft)
        {
            ++erases;
        }
        else
        {
            right = newRight;
        }
    }

    return erases;
}