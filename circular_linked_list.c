#include <stdio.h>
#include <stdlib.h>

// Structure for circular linked list node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to create an empty circular linked list
struct Node* createList() {
    return NULL;
}

// Function to insert a node at the beginning
struct Node* insertAtBeginning(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    
    if (head == NULL) {
        newNode->next = newNode; // Point to itself
        return newNode;
    }
    
    // Find the last node
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    
    newNode->next = head;
    last->next = newNode;
    return newNode; // New head
}

// Function to insert a node at the end
struct Node* insertAtEnd(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    
    if (head == NULL) {
        newNode->next = newNode; // Point to itself
        return newNode;
    }
    
    // Find the last node
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    
    newNode->next = head;
    last->next = newNode;
    return head;
}

// Function to insert a node after a given position
struct Node* insertAfterPosition(struct Node* head, int data, int position) {
    if (position < 1) {
        printf("Invalid position!\n");
        return head;
    }
    
    if (position == 1) {
        return insertAtBeginning(head, data);
    }
    
    struct Node* newNode = createNode(data);
    struct Node* current = head;
    int count = 1;
    
    do {
        current = current->next;
        count++;
    } while (current != head && count < position - 1);
    
    if (current == head && count < position - 1) {
        printf("Position out of range!\n");
        free(newNode);
        return head;
    }
    
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

// Function to delete the first node
struct Node* deleteFirst(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    if (head->next == head) {
        // Only one node
        free(head);
        return NULL;
    }
    
    // Find the last node
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    
    struct Node* temp = head;
    head = head->next;
    last->next = head;
    free(temp);
    return head;
}

// Function to delete the last node
struct Node* deleteLast(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    if (head->next == head) {
        // Only one node
        free(head);
        return NULL;
    }
    
    // Find the second last node
    struct Node* current = head;
    while (current->next->next != head) {
        current = current->next;
    }
    
    free(current->next);
    current->next = head;
    return head;
}

// Function to delete a node with given data
struct Node* deleteNode(struct Node* head, int data) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    if (head->data == data) {
        return deleteFirst(head);
    }
    
    struct Node* current = head;
    do {
        if (current->next->data == data) {
            struct Node* temp = current->next;
            current->next = temp->next;
            free(temp);
            return head;
        }
        current = current->next;
    } while (current != head);
    
    printf("Data not found!\n");
    return head;
}

// Function to traverse and display the list
void traverse(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    printf("Circular Linked List: ");
    struct Node* current = head;
    do {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != head);
    printf("(back to %d)\n", head->data);
}

// Function to get the length of the list
int getLength(struct Node* head) {
    if (head == NULL) {
        return 0;
    }
    
    int count = 0;
    struct Node* current = head;
    do {
        count++;
        current = current->next;
    } while (current != head);
    return count;
}

// Function to free the entire list
void freeList(struct Node* head) {
    if (head == NULL) {
        return;
    }
    
    struct Node* current = head->next;
    while (current != head) {
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(head);
}

// Function to check if list is empty
int isEmpty(struct Node* head) {
    return head == NULL;
}

int main() {
    struct Node* head = createList();
    int choice, data, position;
    
    printf("=== Circular Linked List Operations ===\n");
    
    do {
        printf("\n1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert after position\n");
        printf("4. Delete first node\n");
        printf("5. Delete last node\n");
        printf("6. Delete node with data\n");
        printf("7. Traverse list\n");
        printf("8. Get length\n");
        printf("9. Check if empty\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data to insert at beginning: ");
                scanf("%d", &data);
                head = insertAtBeginning(head, data);
                printf("Node inserted at beginning!\n");
                break;
                
            case 2:
                printf("Enter data to insert at end: ");
                scanf("%d", &data);
                head = insertAtEnd(head, data);
                printf("Node inserted at end!\n");
                break;
                
            case 3:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &position);
                head = insertAfterPosition(head, data, position);
                break;
                
            case 4:
                head = deleteFirst(head);
                printf("First node deleted!\n");
                break;
                
            case 5:
                head = deleteLast(head);
                printf("Last node deleted!\n");
                break;
                
            case 6:
                printf("Enter data to delete: ");
                scanf("%d", &data);
                head = deleteNode(head, data);
                break;
                
            case 7:
                traverse(head);
                break;
                
            case 8:
                printf("Length of list: %d\n", getLength(head));
                break;
                
            case 9:
                if (isEmpty(head)) {
                    printf("List is empty!\n");
                } else {
                    printf("List is not empty!\n");
                }
                break;
                
            case 10:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 10);
    
    freeList(head);
    return 0;
} 