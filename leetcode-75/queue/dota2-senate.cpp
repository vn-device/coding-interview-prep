#include <string>
#include <deque>

/*
 * Algorithm & Systems Analysis: Dota2 Senate (Dual-Queue Circular Simulation)
 *
 * 1. Greedy Optimal Strategy & Turn-Order Modeling:
 *    - Every active senator maximizes their party's chance of winning by banning the
 *      earliest-acting opposing senator who has not yet been banned.
 *    - Seeding two separate FIFO queues (`radiant`, `dire`) with each senator's starting
 *      index maintains both parties in strictly ascending turn order without mutating
 *      the input string or tracking per-element banned flags.
 *
 * 2. Circular Round-Wrapping via `+ n` Offset:
 *    - On each iteration, the front indices (`rIdx`, `dIdx`) are popped and compared.
 *      The smaller index acts first, permanently eliminates the opponent (discarded), and
 *      re-enqueues itself with `winnerIdx + n`.
 *    - Adding `n` places the survivor after every remaining senator in the current round,
 *      preserving exact circular turn order across rounds without modulo arithmetic.
 *
 * 3. Integer Overflow & Container Choice:
 *    - Under LeetCode 649 constraints (`n <= 10^4`), `winnerIdx + n` stays well below
 *      signed 32-bit `int` max (at most ~`n^2` if one queue shrinks slowly; worst-case
 *      `2 * n` steps keep max index around `n * 2` to `n * log n`).
 *    - Uses `std::deque<int>` directly instead of `std::queue<int>` to avoid adapter
 *      wrapper boilerplate while keeping O(1) `pop_front()` and `push_back()`.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — seeding scans `senate` once, and each `while` iteration
 *      permanently removes one senator, bounding the loop to at most N - 1 steps.
 *    - Space Complexity: O(N) — `radiant` and `dire` collectively hold at most N indices.
 */
std::string predictPartyVictory(const std::string& senate)
{
    const int n = static_cast<int>(senate.size());
    std::deque<int> radiant;
    std::deque<int> dire;

    // Seed both queues with each senator's initial turn index
    for (int i = 0; i < n; ++i)
    {
        if (senate[i] == 'R')
        {
            radiant.push_back(i);
        }
        else
        {
            dire.push_back(i);
        }
    }

    // Simulate rounds until one party has no active senators left
    while (!radiant.empty() && !dire.empty())
    {
        const int rIdx = radiant.front();
        const int dIdx = dire.front();
        radiant.pop_front();
        dire.pop_front();

        // Smaller index acts first, bans the opponent, and re-queues for the next round (+n)
        if (rIdx < dIdx)
        {
            radiant.push_back(rIdx + n);
        }
        else
        {
            dire.push_back(dIdx + n);
        }
    }

    return radiant.empty() ? "Dire" : "Radiant";
}