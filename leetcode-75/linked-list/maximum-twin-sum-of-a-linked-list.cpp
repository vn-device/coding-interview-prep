#include <algorithm>

struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/*
 * Refactoring Diff Summary: Initial vs. Cleaned-Up Implementation (LC 2130)
 *
 * 1. Explicit Header Inclusion:
 *    - Added `#include <algorithm>` so `std::max` does not rely on implicit transitive
 *      includes from the test driver.
 *
 * 2. Fast/Slow Midpoint Alignment (Eliminating Delayed `slow` Initialization):
 *    - Initial: Initialized `slow = nullptr` and branched (`if (slow == nullptr)`) on every
 *      iteration so `slow` stopped one node before the midpoint (`n / 2 - 1`).
 *    - Cleaned-Up: Starts both `slow = head` and `fast = head`, advancing `slow` once and
 *      `fast` twice per iteration with zero branches so `slow` lands directly on the first
 *      node of the second half (`n / 2`).
 *
 * 3. Elimination of Structural List Splitting:
 *    - Initial: Explicitly severed the list into two disconnected chains (`ListNode* rightHalf = slow->next;
 *      slow->next = nullptr;`) before reversing the second half.
 *    - Cleaned-Up: Reverses in place starting directly at `slow`. Even though the last node of
 *      the left half still points to the tail of the reversed right half, the reversed right
 *      chain terminates cleanly at `nullptr` after `n / 2` nodes.
 *
 * 4. Simplified Twin-Traversal Termination Condition:
 *    - Initial: Checked both halves in the loop guard (`while (curr1 != nullptr && curr2 != nullptr)`).
 *    - Cleaned-Up: Checks only the reversed right-half cursor (`while (right != nullptr)`),
 *      since `right` is guaranteed to reach `nullptr` in exactly `n / 2` steps.
 */
int pairSum(ListNode* head)
{
    // 1. Advance slow to the start of the second half (node n / 2)
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // 2. Reverse the second half in place
    ListNode* prev = nullptr;
    ListNode* curr = slow;

    while (curr != nullptr)
    {
        ListNode* nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    // 3. Walk both halves inward simultaneously to compute max twin sum
    int maxTwinSum = 0;
    ListNode* left = head;
    ListNode* right = prev;

    while (right != nullptr)
    {
        maxTwinSum = std::max(maxTwinSum, left->val + right->val);
        left = left->next;
        right = right->next;
    }

    return maxTwinSum;
}

// int pairSum(ListNode* head)
// {
//     ListNode* fast = head;
//     ListNode* slow = nullptr;

//     // Use fast pointer alg to reach before middle of list
//     while (fast != nullptr && fast->next != nullptr)
//     {
//         fast = fast->next->next;

//         if (slow == nullptr)
//         {
//             slow = head;
//         }
//         else
//         {
//             slow = slow->next;
//         }
//     }

//     // Break list in half
//     ListNode* rightHalf = slow->next;
//     slow->next = nullptr;

//     // Reverse right half of list
//     ListNode* curr = rightHalf;
//     ListNode* reverseHead = nullptr;

//     while (curr != nullptr)
//     {
//         ListNode *temp = curr->next;
//         curr->next = reverseHead;
//         reverseHead = curr;
//         curr = temp;
//     }

//     // Find max twin sum
//     ListNode* curr1 = head;
//     ListNode* curr2 = reverseHead;
//     int twinSum = 0;

//     while (curr1 != nullptr && curr2 != nullptr)
//     {
//         twinSum = std::max(twinSum, curr1->val + curr2->val);
//         curr1 = curr1->next;
//         curr2 = curr2->next;
//     }

//     return twinSum;
// }