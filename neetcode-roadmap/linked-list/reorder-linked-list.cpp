//==============================================================================
// LeetCode #143 / NeetCode: Reorder List
// Strategy: Midpoint Split + In-Place Suffix Reversal + Alternating Zipper Merge
//==============================================================================
/*
    Complexity Analysis:
    - Time Complexity: O(N) where N is the number of nodes in the list.
      - Phase 1 (Midpoint scan): N / 2 steps.
      - Phase 2 (Suffix reversal): N / 2 steps.
      - Phase 3 (Alternating merge): N / 2 steps.
      - Total work: ~1.5N pointer operations, strictly O(N).
    - Auxiliary Space: O(1) strictly register-resident pointer variables.
      - Zero heap allocations and zero O(N) auxiliary arrays or stacks.

    Algorithmic & Hardware Invariants:
    1. Clean Partition Boundary (fast = head->next):
       - Ensures 'slow' stops on the tail of the first half for both odd and
         even list lengths; setting slow->next = nullptr severs the halves and
         prevents cyclic links during the merge phase.
    2. Dual Forward-Link Caching in Zipper Merge:
       - Saving both tmp1 = first->next and tmp2 = second->next before mutating
         pointers prevents losing access to either list suffix.
    3. Asymmetric Termination Guarantee:
       - len(first) >= len(second) always holds; checking (second != nullptr)
         terminates safely without null dereferences on odd-length lists.
*/
struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

void reorderList(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    // Phase 1: Locate end of first half using slow/fast pointers
    ListNode* slow = head;
    ListNode* fast = head->next;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Split list into two independent halves
    ListNode* second = slow->next;
    slow->next = nullptr;

    // Phase 2: Reverse the second half in-place
    ListNode* prev = nullptr;
    while (second != nullptr)
    {
        ListNode* nextTemp = second->next;
        second->next = prev;
        prev = second;
        second = nextTemp;
    }

    // Phase 3: Interleave first half (head) and reversed second half (prev)
    ListNode* first = head;
    second = prev;

    while (second != nullptr)
    {
        ListNode* tmp1 = first->next;
        ListNode* tmp2 = second->next;

        first->next = second;
        second->next = tmp1;

        first = tmp1;
        second = tmp2;
    }
}