/*
 * Code Flow & Execution Pipeline: Minimum Flips to Make a OR b Equal to c (LC 1318)
 *
 * 1. Accumulator & Loop Condition:
 *    - Initializes `flips = 0` and loops while `a > 0 || b > 0 || c > 0`, terminating as soon
 *      as all remaining higher-order bits across all three operands are zero (avoiding a fixed
 *      32-iteration scan on small inputs).
 *
 * 2. Least-Significant Bit Extraction (`& 1`):
 *    - Masks out the current rightmost bit of each operand (`bitA = a & 1`, `bitB = b & 1`,
 *      `bitC = c & 1`) to evaluate `(bitA | bitB) == bitC` independently at the current bit position.
 *
 * 3. Asymmetric Flip Evaluation:
 *    - Case `bitC == 0`: Both operand bits must be cleared to `0` so their bitwise OR evaluates
 *      to `0`; adds `(bitA + bitB)` directly (0, 1, or 2 flips without extra branching).
 *    - Case `bitC == 1`: At least one operand bit must be `1`; adds `1` flip only when both
 *      bits are currently zero (`bitA == 0 && bitB == 0`).
 *
 * 4. Right Shift & Return:
 *    - Shifts `a`, `b`, and `c` right by 1 bit (`>>= 1`) to advance to the next bit position,
 *      returning the accumulated `flips` count upon loop exit.
 *
 * 5. Complexity:
 *    - Time Complexity: O(log(max(a, b, c))) — bounded by the bit-width of the largest input
 *      (at most 31 iterations for positive 32-bit signed integers).
 *    - Auxiliary Space: O(1) — uses only stack-allocated integer variables.
 */
int minFlips(int a, int b, int c)
{
    int flips = 0;

    while (a > 0 || b > 0 || c > 0)
    {
        int bitA = a & 1;
        int bitB = b & 1;
        int bitC = c & 1;

        if (bitC == 0)
        {
            flips += (bitA + bitB);
        }

        // else if (bitC == 1)
        else if (bitA == 0 && bitB == 0)
        {
            ++flips;
        }

        a >>= 1;
        b >>= 1;
        c >>= 1;
    }

    return flips;
}