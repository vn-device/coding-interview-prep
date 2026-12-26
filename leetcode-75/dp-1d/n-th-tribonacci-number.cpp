/*
 * Code Flow & Execution Pipeline: N-th Tribonacci Number (LC 1137)
 *
 * 1. Base-Case Initialization:
 *    - Seeds the first three Tribonacci values (`t0 = 0`, `t1 = 1`, `t2 = 1`) and returns
 *      immediately for base cases `n == 0` (`0`) and `n <= 2` (`1`).
 *
 * 2. Bottom-Up Rolling Tabulation (`for (int i = 3; i <= n; ++i)`):
 *    - Computes `next = t0 + t1 + t2` at each step `i`.
 *    - Shifts the 3-element sliding window forward (`t0 = t1`, `t1 = t2`, `t2 = next`),
 *      discarding older states that are no longer needed for future transitions.
 *
 * 3. Complexity:
 *    - Time Complexity: O(N) — performs a single linear pass of N - 2 additions.
 *    - Auxiliary Space: O(1) — uses three stack-allocated scalar integers regardless of N.
 */
int tribonacci(int n)
{
    if (n == 0)
    {
        return 0;
    }

    if (n <= 2)
    {
        return 1;
    }

    int t0 = 0;
    int t1 = 1;
    int t2 = 1;

    for (int i = 3; i <= n; ++i)
    {
        int next = t0 + t1 + t2;
        t0 = t1;
        t1 = t2;
        t2 = next;
    }

    return t2;
}

// int tribonacci(int n)
// {
//     int seq[38] = {0, 1, 1};

//     for (int i = 3; i <= n; ++i)
//     {
//         seq[i] = seq[i - 3] + seq[i - 2] + seq[i - 1];
//     }

//     return seq[n];
// }