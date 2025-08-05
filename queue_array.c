#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Structure for queue using array
struct Queue {
    int data[MAX_SIZE];
    int front;
    int rear;
    int size;
};

// Function to create an empty queue
struct Queue* createQueue() {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    if (queue == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    return queue;
}

// Function to check if queue is empty
int isEmpty(struct Queue* queue) {
    return queue->size == 0;
}

// Function to check if queue is full
int isFull(struct Queue* queue) {
    return queue->size == MAX_SIZE;
}

// Function to enqueue an element
void enqueue(struct Queue* queue, int data) {
    if (isFull(queue)) {
        printf("Queue Overflow! Cannot enqueue %d\n", data);
        return;
    }
    
    queue->rear = (queue->rear + 1) % MAX_SIZE;
    queue->data[queue->rear] = data;
    queue->size++;
    printf("%d enqueued to queue\n", data);
}

// Function to dequeue an element
int dequeue(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue Underflow! Cannot dequeue from empty queue\n");
        return -1;
    }
    
    int data = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_SIZE;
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
    
    return queue->data[queue->front];
}

// Function to display the queue
void display(struct Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Queue (front to rear): ");
    int count = 0;
    int index = queue->front;
    
    while (count < queue->size) {
        printf("%d ", queue->data[index]);
        index = (index + 1) % MAX_SIZE;
        count++;
    }
    printf("\n");
}

// Function to get the size of the queue
int getSize(struct Queue* queue) {
    return queue->size;
}

// Function to clear the queue
void clearQueue(struct Queue* queue) {
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    printf("Queue cleared!\n");
}

// Function to free the queue
void freeQueue(struct Queue* queue) {
    free(queue);
}

int main() {
    struct Queue* queue = createQueue();
    int choice, data;
    
    printf("=== Queue Implementation using Array ===\n");
    
    do {
        printf("\n1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check if empty\n");
        printf("6. Check if full\n");
        printf("7. Get size\n");
        printf("8. Clear queue\n");
        printf("9. Exit\n");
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
                if (isFull(queue)) {
                    printf("Queue is full!\n");
                } else {
                    printf("Queue is not full!\n");
                }
                break;
                
            case 7:
                printf("Size of queue: %d\n", getSize(queue));
                break;
                
            case 8:
                clearQueue(queue);
                break;
                
            case 9:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 9);
    
    freeQueue(queue);
    return 0;
} 