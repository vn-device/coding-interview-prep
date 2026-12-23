struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/*
 * Code Flow & Execution Pipeline: Delete the Middle Node of a Linked List (LC 2095)
 *
 * 1. Base-Case Guard (0 or 1 Node):
 *    - Checks `head == nullptr || head->next == nullptr` upfront and returns `nullptr`.
 *    - Note on `delete head;` in this branch: in standalone manual-ownership code, freeing
 *      `head` prevents a 1-node leak; under LeetCode's test harness, remove `delete head;`
 *      because the driver retains the original `head` pointer and calls
 *      `__ListNodeUtils__::freeList(head)` at teardown (causing a heap-use-after-free).
 *
 * 2. Offset Fast/Slow Pointer Initialization:
 *    - Anchors `slow = head` and gives `fast` a two-node head start at `head->next->next`.
 *    - Because `fast` advances twice as fast as `slow`, `slow` is positioned one node
 *      before the floor(N / 2) middle node when `fast` reaches the end of the list.
 *
 * 3. Single-Pass Traversal (`while (fast != nullptr && fast->next != nullptr)`):
 *    - Advances `fast` by two nodes and `slow` by one node per iteration without needing a
 *      third `prev` pointer or a separate pass to count list length.
 *
 * 4. In-Place Unlinking & Deallocation:
 *    - Captures `target = slow->next`, bypasses it via `slow->next = target->next` (valid
 *      for both interior nodes and the 2-node tail case where `target->next == nullptr`),
 *      frees `target`, and returns the intact `head`.
 *
 * 5. Complexity:
 *    - Time Complexity: O(N) — single pass traversing approximately N / 2 steps.
 *    - Auxiliary Space: O(1) — uses only three stack-allocated node pointers (`slow`, `fast`, `target`).
 */
ListNode* deleteMiddle(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return nullptr;
    }

    ListNode* slow = head;
    ListNode* fast = head->next->next;

    while (fast != nullptr && fast->next != nullptr)
    {
        fast = fast->next->next;
        slow = slow->next;
    }

    ListNode* target = slow->next;
    slow->next = target->next;
    delete target;

    return head;
}