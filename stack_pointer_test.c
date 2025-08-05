#include <stdio.h>
#include "stack_pointer.c"

int main() {
    struct Stack* stack = createStack();
    printf("Test: Push 10, 20, 30\n");
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    display(stack);

    printf("Test: Peek\n");
    printf("Top element: %d\n", peek(stack));

    printf("Test: Pop\n");
    pop(stack);
    display(stack);

    printf("Test: Get size\n");
    printf("Size: %d\n", getSize(stack));

    printf("Test: Clear stack\n");
    clearStack(stack);
    display(stack);

    freeStack(stack);
    return 0;
} 