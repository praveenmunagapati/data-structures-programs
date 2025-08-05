#include <stdio.h>
#include "doubly_linked_list.c"

int main() {
    struct Node* head = createList();
    printf("Test: Insert at end 10, 20, 30\n");
    head = insertAtEnd(head, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    traverseForward(head);
    traverseBackward(head);

    printf("Test: Insert at beginning 5\n");
    head = insertAtBeginning(head, 5);
    traverseForward(head);

    printf("Test: Insert 15 after position 2\n");
    head = insertAfterPosition(head, 15, 2);
    traverseForward(head);

    printf("Test: Delete first node\n");
    head = deleteFirst(head);
    traverseForward(head);

    printf("Test: Delete last node\n");
    head = deleteLast(head);
    traverseForward(head);

    printf("Test: Delete node with data 15\n");
    head = deleteNode(head, 15);
    traverseForward(head);

    printf("Test: Get length\n");
    printf("Length: %d\n", getLength(head));

    freeList(head);
    return 0;
} 