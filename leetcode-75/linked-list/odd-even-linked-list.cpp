struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/*
 * Code Flow & Execution Pipeline: Odd Even Linked List (LC 328)
 *
 * 1. Base-Case Guard (0 or 1 Node):
 *    - Returns `head` immediately when `head == nullptr || head->next == nullptr`, since
 *      zero- and single-node lists are already partitioned with no even-indexed nodes.
 *
 * 2. Dual-Chain Cursor & Anchor Initialization:
 *    - Initializes `odd = head` (tail of the 1-indexed odd chain) and `even = head->next`
 *      (tail of the 1-indexed even chain).
 *    - Saves `evenHead = even` so the head of the even chain remains reachable after
 *      `even` advances to the end of the list.
 *
 * 3. Interleaved Pointer Re-Linking (`while (even != nullptr && even->next != nullptr)`):
 *    - Bypasses the current `even` node to link the next odd node (`odd->next = even->next`),
 *      then advances `odd = odd->next`.
 *    - Bypasses the newly linked `odd` node to link the next even node (`even->next = odd->next`),
 *      then advances `even = even->next` (settling on `nullptr` for odd-length lists or the
 *      final node for even-length lists).
 *
 * 4. Chain Concatenation & Return:
 *    - Appends the preserved even sublist onto the tail of the odd sublist (`odd->next = evenHead`)
 *      and returns the original `head`.
 *
 * 5. Complexity:
 *    - Time Complexity: O(N) — single linear pass visiting each node once.
 *    - Auxiliary Space: O(1) — re-links existing nodes in place using only three stack-allocated
 *      pointers (`odd`, `even`, `evenHead`).
 */
ListNode* oddEvenList(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        // Deal w/ edge case where either 0 / 1 nodes
        return head;
    }

    ListNode* odd = head;
    ListNode* even = head->next;
    ListNode* evenHead = even;

    while (even != nullptr && even->next != nullptr)
    {
        odd->next = even->next;
        odd = odd->next;

        even->next = odd->next;
        even = even->next;
    }

    odd->next = evenHead;

    return head;
}