//==============================================================================
// LeetCode #19 / NeetCode: Remove Nth Node From End of List
// Strategy: Single-Pass Fixed-Gap Two Pointers with Stack-Allocated Sentinel
//==============================================================================
/*
    Complexity Analysis:
    - Time Complexity: O(N) where N is the number of nodes in the list.
      - Single linear traversal; 'first' visits N nodes and 'second' visits N - n nodes.
    - Auxiliary Space: O(1) strictly stack-resident sentinel and two pointer registers.
      - Zero heap allocations.

    Algorithmic & Hardware Invariants:
    1. Fixed-Gap Offset Invariant:
       - Advancing 'first' n steps ahead of 'head' while anchoring 'second' at
         &dummy (one hop before 'head') maintains a constant gap of n + 1 nodes.
       - When 'first' reaches nullptr, 'second' sits directly on the predecessor
         of the target node.
    2. Branchless Head/Middle/Tail Unlinking:
       - The stack sentinel 'dummy' eliminates special-case branches for deleting
         the head node (n == N) or the tail node (n == 1).
*/
struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

ListNode* removeNthFromEnd(ListNode* head, int n)
{
    ListNode dummy(0, head);
    ListNode* first = head;
    ListNode* second = &dummy;

    // Advance 'first' n steps ahead to establish an (n + 1)-node gap from 'second'
    for (int i = 0; i < n; ++i)
    {
        if (first == nullptr)
        {
            return head;
        }
        first = first->next;
    }

    // Shift both pointers in lockstep until 'first' walks off the tail
    while (first != nullptr)
    {
        first = first->next;
        second = second->next;
    }

    // Unlink and reclaim the target node (handles head, middle, and tail uniformly)
    ListNode* target = second->next;
    second->next = target->next;
    delete target;

    return dummy.next;
}

// ListNode *removeNthFromEnd(ListNode *head, int n)
// {
//     ListNode *first = head;
//     ListNode *second = nullptr;

//     for (int i = 0; i < n; ++i)
//     {
//         first = first->next;
//     }

//     while (first != nullptr)
//     {
//         first = first->next;

//         if (second == nullptr)
//         {
//             second = head;
//         }
//         else
//         {
//             second = second->next;
//         }
//     }

//     if (second == nullptr)
//     {
//         ListNode *nextTemp = head->next;
//         delete head;
//         head = nextTemp;
//     }
//     else if (second->next != nullptr && second->next->next != nullptr)
//     {
//         ListNode *nextTemp = second->next->next;
//         delete second->next;
//         second->next = nextTemp;
//     }
//     else
//     {
//         delete second->next;
//         second->next = nullptr;
//     }

//     return head;
// }