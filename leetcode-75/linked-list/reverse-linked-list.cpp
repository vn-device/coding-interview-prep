struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/*
 * Code Flow & Execution Pipeline: Reverse Linked List (LC 206)
 *
 * 1. Cursor Initialization:
 *    - Sets `curr = head` to track the next unreversed node and `prev = nullptr` to represent
 *      the growing reversed prefix (and the new tail terminator for the original head).
 *
 * 2. Iterative Three-Pointer Reversal (`while (curr != nullptr)`):
 *    - Preserves Next Link: Captures `ListNode* temp = curr->next;` before mutating
 *      pointers so the remainder of the unreversed list is not lost.
 *    - Reverses Link Direction: Redirects `curr->next = prev;` to point backward into the
 *      already-reversed sublist.
 *    - Advances Cursors: Shifts `prev = curr;` and `curr = temp;` forward by one node.
 *
 * 3. Termination & Edge-Case Handling:
 *    - Exits when `curr == nullptr`, at which point `prev` points to the former tail (now
 *      the new head of the reversed list).
 *    - Naturally handles empty lists (`head == nullptr` skips the loop and returns `nullptr`)
 *      and single-node lists without separate branching.
 *
 * 4. Complexity:
 *    - Time Complexity: O(N) — single linear pass visiting each node once.
 *    - Auxiliary Space: O(1) — rewires links in place using only stack-allocated pointers.
 */
ListNode* reverseList(ListNode* head)
{
    ListNode* curr = head;
    ListNode* prev = nullptr;

    while (curr != nullptr)
    {
        ListNode *temp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = temp;
    }

    return prev;
}