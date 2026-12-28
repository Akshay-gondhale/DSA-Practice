
#include <bits/stdc++.h>
using namespace std;

/**
 * @brief Represents a node in a singly linked list.
 */
class Node
{
public:
    int data;
    Node *next;

    Node(int data, Node *next = NULL)
    {
        this->data = data;
        this->next = next;
    }
};

/**
 * @brief Prints all nodes in the linked list.
 *
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
void printLL(Node *head)
{
    Node *pointer = head;

    while (pointer != NULL)
    {
        cout << pointer->data << " || " << pointer << endl;
        pointer = pointer->next;
    }

    cout << endl;
}

/**
 * @brief Sorts a linked list containing only 0, 1 and 2.
 *
 * Separates existing nodes into three lists and connects them.
 * Original nodes are reused; their data is not modified.
 *
 * Time Complexity: O(n)
 * Auxiliary Space Complexity: O(1)
 *
 * @param head Pointer to the original linked list.
 * @return Node* Head of the sorted linked list.
 */
Node *sortLL(Node *head)
{
    Node *zeroHead = NULL;
    Node *zeroTail = NULL;

    Node *oneHead = NULL;
    Node *oneTail = NULL;

    Node *twoHead = NULL;
    Node *twoTail = NULL;

    Node *pointer = head;

    // Distribute existing nodes into three separate lists.
    while (pointer != NULL)
    {
        // Preserve the original next node before detaching.
        Node *nextNode = pointer->next;

        // Detach the current node from the original list.
        pointer->next = NULL;

        if (pointer->data == 0)
        {
            if (zeroHead == NULL)
            {
                zeroHead = pointer;
                zeroTail = pointer;
            }
            else
            {
                zeroTail->next = pointer;
                zeroTail = pointer;
            }
        }
        else if (pointer->data == 1)
        {
            if (oneHead == NULL)
            {
                oneHead = pointer;
                oneTail = pointer;
            }
            else
            {
                oneTail->next = pointer;
                oneTail = pointer;
            }
        }
        else if (pointer->data == 2)
        {
            if (twoHead == NULL)
            {
                twoHead = pointer;
                twoTail = pointer;
            }
            else
            {
                twoTail->next = pointer;
                twoTail = pointer;
            }
        }

        // Continue traversing the original list.
        pointer = nextNode;
    }

    // Connect the three lists while handling empty lists.
    Node *newHead = NULL;
    Node *resultTail = NULL;

    if (zeroHead != NULL)
    {
        newHead = zeroHead;
        resultTail = zeroTail;
    }

    if (oneHead != NULL)
    {
        if (newHead == NULL)
        {
            newHead = oneHead;
        }
        else
        {
            resultTail->next = oneHead;
        }

        resultTail = oneTail;
    }

    if (twoHead != NULL)
    {
        if (newHead == NULL)
        {
            newHead = twoHead;
        }
        else
        {
            resultTail->next = twoHead;
        }

        resultTail = twoTail;
    }

    // Ensure the final node points to NULL.
    if (resultTail != NULL)
    {
        resultTail->next = NULL;
    }

    return newHead;
}

int main()
{
    // Build: 1 -> 0 -> 0 -> 2 -> 1
    Node *head = new Node(1);
    head->next = new Node(0);
    head->next->next = new Node(0);
    head->next->next->next = new Node(2);
    head->next->next->next->next = new Node(1);

    cout << "Original list:" << endl;
    printLL(head);

    head = sortLL(head);

    cout << "Sorted list:" << endl;
    printLL(head);

    return 0;
}
