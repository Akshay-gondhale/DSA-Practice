// https://www.geeksforgeeks.org/problems/check-if-linked-list-is-pallindrome/1
#include <bits/stdc++.h>
using namespace std;

/**
 * @class Node
 * @brief A node of a singly linked list.
 */
class Node
{
public:
    int data;   // value stored in the node
    Node *next; // pointer to the next node, NULL for the last node

    /**
     * @brief Creates a new node.
     *
     * @param {int} data - Value to store in the node.
     * @param {Node*} [next=NULL] - Node that comes after this one.
     *
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    Node(int data, Node *next = NULL)
    {
        this->data = data;
        this->next = next;
    }
};

/**
 * @brief Prints the linked list in the form a->b->NULL.
 *
 * @param {Node*} head - First node of the list.
 * @returns {void}
 *
 * Time Complexity: O(N), every node is visited once.
 * Space Complexity: O(1)
 */
void printLL(Node *head)
{
    Node *pointer = head;

    while (pointer != NULL)
    {
        cout << pointer->data << "->";
        pointer = pointer->next;
    }

    cout << "NULL" << endl;
}

/**
 * @brief Reverses a linked list in place (iterative).
 *
 * @param {Node*} head - First node of the list to reverse.
 * @returns {Node*} Head of the reversed list.
 *
 * Time Complexity: O(N), every node is visited once.
 * Space Complexity: O(1), only three pointers are used.
 */
Node *reverseLL(Node *head)
{
    Node *pointer = head;
    Node *prevPointer = NULL;
    while (pointer != NULL)
    {
        Node *nextPointer = pointer->next; // save the rest of the list
        pointer->next = prevPointer;       // flip the link backwards
        prevPointer = pointer;             // move both pointers forward
        pointer = nextPointer;
    }
    return prevPointer; // last node visited is the new head
}

/**
 * @brief Checks whether a linked list reads the same forwards and backwards.
 *
 * Approach:
 * 1. Find the middle node using slow and fast pointers.
 * 2. Reverse the second half of the list.
 * 3. Compare the first half with the reversed second half.
 *
 * @param {Node*} head - First node of the list, must not be NULL.
 * @returns {bool} true if the list is a palindrome, otherwise false.
 *
 * @note The list is modified: the second half stays reversed after the call.
 *
 * Time Complexity: O(N), finding the middle, reversing and comparing are each O(N).
 * Space Complexity: O(1), the list is reversed in place.
 */
bool isPalindrom(Node *head)
{
    // Step 1: find the middle.
    // slowPointer moves 1 step and fastPointer moves 2 steps, so slowPointer
    // stops at the last node of the first half (the centre node if N is odd).
    Node *slowPointer = head;
    Node *fastPointer = head;
    while (fastPointer->next != NULL && fastPointer->next->next != NULL)
    {
        slowPointer = slowPointer->next;
        fastPointer = fastPointer->next->next;
    }

    // Step 2: reverse the second half and attach it back to the middle node.
    Node *midElement = slowPointer;
    Node *midPlusOne = slowPointer->next;
    Node *reversedSecondHalfHead = reverseLL(midPlusOne);
    midElement->next = reversedSecondHalfHead;

    // Step 3: compare both halves node by node.
    // The second half is never longer than the first, so it controls the loop.
    Node *startPointer = head;
    Node *secondHalfPointer = midElement->next;
    while (secondHalfPointer != NULL)
    {
        if (startPointer->data != secondHalfPointer->data)
        {
            return false; // mismatch, not a palindrome
        }
        startPointer = startPointer->next;
        secondHalfPointer = secondHalfPointer->next;
    }

    return true;
}

/**
 * @brief Builds the list 0->1->1->0 and checks whether it is a palindrome.
 *
 * @returns {int} 0 on successful execution.
 *
 * Time Complexity: O(N)
 * Space Complexity: O(N), for the N nodes of the list.
 */
int main()
{
    Node *head = new Node(0);
    head->next = new Node(1);
    head->next->next = new Node(1);
    head->next->next->next = new Node(0);

    cout << "Input LL: " << endl;
    printLL(head);

    bool isLLPalindrom = isPalindrom(head);
    cout << (isLLPalindrom ? "Linked list is palindrom" : "Linked list is NOT palindrom") << endl;
}
