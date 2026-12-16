#include <vector>

/*
 * Architectural & Control-Flow Comparison: Initial vs. Cleaned-Up Implementation
 *
 * 1. Unified Collision Loop & Elimination of Post-Loop Checks:
 *    - Initial: Split collision handling across two phases—a `while` loop checking
 *      `result.back() <= incomingSize` for equal/smaller stack tops, followed by a separate
 *      `if (!result.empty() && incomingLeft && result.back() > incomingSize)` check after
 *      the loop to detect if a larger right-moving asteroid survived.
 *    - Cleaned-Up: Uses a single `while (!stack.empty() && stack.back() > 0 && incoming < 0)`
 *      loop covering the exact physical collision invariant (top moving right, incoming
 *      moving left) and resolves all three size outcomes (`<`, `==`, `>`) in one place.
 *
 * 2. Elimination of Redundant Per-Iteration State Variables:
 *    - Initial: Allocated helper state (`incomingLeft`, `incomingSize`, `prev`) on every
 *      iteration, even when `incoming > 0` could never trigger a collision.
 *    - Cleaned-Up: Evaluates `incoming < 0` directly in the loop condition and compares
 *      `stack.back()` against `-incoming` only when a collision actually occurs, reducing
 *      redundant branching and register pressure.
 *
 * 3. Positive Survival Flag (`survived` vs. `incomingDestroyed`):
 *    - Initial: Tracked negative destruction (`bool incomingDestroyed = false`) and inverted
 *      it (`if (!incomingDestroyed)`) before pushing.
 *    - Cleaned-Up: Tracks positive survival (`bool survived = true`), making the final
 *      `if (survived)` push condition read directly without double negation.
 */
std::vector<int> asteroidCollision(const std::vector<int>& asteroids)
{
    std::vector<int> stack;
    stack.reserve(asteroids.size());

    for (int incoming : asteroids)
    {
        bool survived = true;

        // A collision occurs if and only if the stack top moves right (> 0)
        // and the incoming asteroid moves left (< 0)
        while (!stack.empty() && stack.back() > 0 && incoming < 0)
        {
            if (stack.back() < -incoming)
            {
                // Top asteroid is smaller and explodes; incoming keeps moving left
                stack.pop_back();
            }
            else if (stack.back() == -incoming)
            {
                // Equal size: both asteroids explode
                stack.pop_back();
                survived = false;
                break;
            }
            else
            {
                // Top asteroid is larger; incoming asteroid explodes
                survived = false;
                break;
            }
        }

        if (survived)
        {
            stack.push_back(incoming);
        }
    }

    return stack;
}

// std::vector<int> asteroidCollision(const std::vector<int>& asteroids)
// {
//     std::vector<int> result;
//     result.reserve(asteroids.size());

//     for (int incoming : asteroids)
//     {
//         bool incomingDestroyed = false;
//         bool incomingLeft = incoming < 0;
//         int incomingSize = incomingLeft ? incoming * -1 : incoming;

//         while (!result.empty() && incomingLeft && result.back() > 0 && result.back() <= incomingSize)
//         {
//             int prev = result.back();
//             result.pop_back();

//             if (prev == incomingSize)
//             {
//                 incomingDestroyed = true;
//                 break;
//             }
//         }

//         if (!result.empty() && incomingLeft && result.back() > incomingSize)
//         {
//             incomingDestroyed = true;
//         }

//         if (!incomingDestroyed)
//         {
//             result.push_back(incoming);
//         }
//     }

//     return result;
// }