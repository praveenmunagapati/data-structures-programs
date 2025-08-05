#include <stdio.h>
#include <stdlib.h>

// Structure for queue node
struct QueueNode {
    int data;
    struct QueueNode* next;
};

// Structure for queue using pointers
struct Queue {
    struct QueueNode* front;
    struct QueueNode* rear;
    int size;
};

// Function to create a new queue node
struct QueueNode* createQueueNode(int data) {
    struct QueueNode* newNode = (struct QueueNode*)malloc(sizeof(struct QueueNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to create an empty queue
struct Queue* createQueue() {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    if (queue == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

// Function to check if queue is empty
int isEmpty(struct Queue* queue) {
    return queue->front == NULL;
}

// Function to enqueue an element
void enqueue(struct Queue* queue, int data) {
    struct QueueNode* newNode = createQueueNode(data);
    
    if (isEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    
    queue->size++;
    printf("%d enqueued to queue\n", data);
}

// Function to dequeue an element
int dequeue(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue Underflow! Cannot dequeue from empty queue\n");
        return -1;
    }
    
    struct QueueNode* temp = queue->front;
    int data = temp->data;
    queue->front = queue->front->next;
    
    // If queue becomes empty
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->size--;
    printf("%d dequeued from queue\n", data);
    return data;
}

// Function to peek at the front element
int peek(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }
    
    return queue->front->data;
}

// Function to display the queue
void display(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Queue (front to rear): ");
    struct QueueNode* current = queue->front;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Function to get the size of the queue
int getSize(struct Queue* queue) {
    return queue->size;
}

// Function to clear the queue
void clearQueue(struct Queue* queue) {
    while (!isEmpty(queue)) {
        dequeue(queue);
    }
    printf("Queue cleared!\n");
}

// Function to free the queue
void freeQueue(struct Queue* queue) {
    while (!isEmpty(queue)) {
        dequeue(queue);
    }
    free(queue);
}

int main() {
    struct Queue* queue = createQueue();
    int choice, data;
    
    printf("=== Queue Implementation using Pointers ===\n");
    
    do {
        printf("\n1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check if empty\n");
        printf("6. Get size\n");
        printf("7. Clear queue\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data to enqueue: ");
                scanf("%d", &data);
                enqueue(queue, data);
                break;
                
            case 2:
                dequeue(queue);
                break;
                
            case 3:
                data = peek(queue);
                if (data != -1) {
                    printf("Front element: %d\n", data);
                }
                break;
                
            case 4:
                display(queue);
                break;
                
            case 5:
                if (isEmpty(queue)) {
                    printf("Queue is empty!\n");
                } else {
                    printf("Queue is not empty!\n");
                }
                break;
                
            case 6:
                printf("Size of queue: %d\n", getSize(queue));
                break;
                
            case 7:
                clearQueue(queue);
                break;
                
            case 8:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 8);
    
    freeQueue(queue);
    return 0;
} 