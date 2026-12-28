// https://www.naukri.com/code360/problems/merge-two-sorted-linked-lists_800332?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_Lovebabbar31stJan2021&leftPanelTabValue=PROBLEM
#include <bits/stdc++.h>
using namespace std;

/**
 * @brief A node of a singly linked list.
 */
class Node
{
public:
    int data;
    Node *next;

    /**
     * @brief Creates a new node.
     *
     * @param data Value stored in the node.
     * @param next Pointer to the following node (NULL by default).
     *
     * Time Complexity:  O(1)
     * Space Complexity: O(1)
     */
    Node(int data, Node *next = NULL)
    {
        this->data = data;
        this->next = next;
    }
};

/**
 * @brief Prints a linked list in the form "1->2->3->NULL".
 *
 * @param head First node of the list (may be NULL).
 *
 * Time Complexity:  O(n), where n is the number of nodes.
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
 * @brief Merges two sorted linked lists into one sorted linked list.
 *
 * The merge is done in place: no new nodes are created, the existing
 * nodes are re-linked. The original lists are therefore modified.
 *
 * Approach:
 *  1. If either list is empty, return the other one.
 *  2. While both lists have nodes, append the smaller of the two current
 *     nodes to the merged list (on a tie, the node from the second list).
 *  3. Once one list ends, append the remaining nodes of the other list.
 *
 * @param head1 Head of the first list, sorted in ascending order.
 * @param head2 Head of the second list, sorted in ascending order.
 * @return Head of the merged sorted list.
 *
 * Time Complexity:  O(n + m), where n and m are the lengths of the lists.
 *                   Each node is visited once.
 * Space Complexity: O(1), only a few pointers are used.
 */
Node *mergeTwoSortedLL(Node *head1, Node *head2)
{
    Node *newLLHead = NULL;
    Node *newLLTail = NULL;
    Node *pointer1 = head1;
    Node *pointer2 = head2;
    if (pointer1 == NULL)
        return head2;
    if (pointer2 == NULL)
        return head1;
    while (pointer1 != NULL || pointer2 != NULL)
    {
        // case1: list one still exists while list 2 already ended. So we are just appending pointer 1 data in newLL
        if (pointer1 != NULL && pointer2 == NULL)
        {
            newLLTail->next = pointer1;
            newLLTail = newLLTail->next;
            pointer1 = pointer1->next;
            continue;
        }
        // case1: list two still exists while list 1 already ended. So we are just appending pointer 2 data in newLL
        if (pointer1 == NULL && pointer2 != NULL)
        {
            newLLTail->next = pointer2;
            newLLTail = newLLTail->next;
            pointer2 = pointer2->next;
            continue;
        }

        // comparing and appending;
        Node *nodeToAppend = NULL;
        if (pointer1->data < pointer2->data)
        {
            nodeToAppend = pointer1;
            pointer1 = pointer1->next;
        }
        else
        {
            nodeToAppend = pointer2;
            pointer2 = pointer2->next;
        }

        if (newLLHead == NULL)
        {
            newLLHead = nodeToAppend;
            newLLTail = nodeToAppend;
        }
        else
        {
            newLLTail->next = nodeToAppend;
            newLLTail = newLLTail->next;
        }
    }

    return newLLHead;
}

/**
 * @brief Builds two sorted lists, merges them and prints the result.
 *
 * @return 0 on successful execution.
 *
 * Time Complexity:  O(n + m)
 * Space Complexity: O(n + m), for the nodes of the two input lists.
 */
int main()
{
    // 1,3,5
    Node *head = new Node(1);
    head->next = new Node(3);
    head->next->next = new Node(5);
    cout << "First LL: " << endl;
    printLL(head);

    // 2,4,5
    Node *head2 = new Node(2);
    head2->next = new Node(4);
    head2->next->next = new Node(5);
    cout << "Second LL: " << endl;
    printLL(head2);

    // merging
    Node *newMergedLL = mergeTwoSortedLL(head, head2);
    cout << "Merged LL:" << endl;
    printLL(newMergedLL);
}