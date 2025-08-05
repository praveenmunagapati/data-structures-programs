#include <stdio.h>
#include "queue_pointer.c"

int main() {
    struct Queue* queue = createQueue();
    printf("Test: Enqueue 10, 20, 30\n");
    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    display(queue);

    printf("Test: Peek\n");
    printf("Front element: %d\n", peek(queue));

    printf("Test: Dequeue\n");
    dequeue(queue);
    display(queue);

    printf("Test: Get size\n");
    printf("Size: %d\n", getSize(queue));

    printf("Test: Clear queue\n");
    clearQueue(queue);
    display(queue);

    freeQueue(queue);
    return 0;
} 