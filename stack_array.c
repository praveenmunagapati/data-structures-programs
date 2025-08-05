#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Structure for stack using array
struct Stack {
    int data[MAX_SIZE];
    int top;
};

// Function to create an empty stack
struct Stack* createStack() {
    struct Stack* stack = (struct Stack*)malloc(sizeof(struct Stack));
    if (stack == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    stack->top = -1;
    return stack;
}

// Function to check if stack is empty
int isEmpty(struct Stack* stack) {
    return stack->top == -1;
}

// Function to check if stack is full
int isFull(struct Stack* stack) {
    return stack->top == MAX_SIZE - 1;
}

// Function to push an element onto the stack
void push(struct Stack* stack, int data) {
    if (isFull(stack)) {
        printf("Stack Overflow! Cannot push %d\n", data);
        return;
    }
    
    stack->data[++stack->top] = data;
    printf("%d pushed to stack\n", data);
}

// Function to pop an element from the stack
int pop(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow! Cannot pop from empty stack\n");
        return -1;
    }
    
    int data = stack->data[stack->top--];
    printf("%d popped from stack\n", data);
    return data;
}

// Function to peek at the top element
int peek(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return -1;
    }
    
    return stack->data[stack->top];
}

// Function to display the stack
void display(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    
    printf("Stack (top to bottom): ");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

// Function to get the size of the stack
int getSize(struct Stack* stack) {
    return stack->top + 1;
}

// Function to clear the stack
void clearStack(struct Stack* stack) {
    stack->top = -1;
    printf("Stack cleared!\n");
}

// Function to free the stack
void freeStack(struct Stack* stack) {
    free(stack);
}

int main() {
    struct Stack* stack = createStack();
    int choice, data;
    
    printf("=== Stack Implementation using Array ===\n");
    
    do {
        printf("\n1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check if empty\n");
        printf("6. Check if full\n");
        printf("7. Get size\n");
        printf("8. Clear stack\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data to push: ");
                scanf("%d", &data);
                push(stack, data);
                break;
                
            case 2:
                pop(stack);
                break;
                
            case 3:
                data = peek(stack);
                if (data != -1) {
                    printf("Top element: %d\n", data);
                }
                break;
                
            case 4:
                display(stack);
                break;
                
            case 5:
                if (isEmpty(stack)) {
                    printf("Stack is empty!\n");
                } else {
                    printf("Stack is not empty!\n");
                }
                break;
                
            case 6:
                if (isFull(stack)) {
                    printf("Stack is full!\n");
                } else {
                    printf("Stack is not full!\n");
                }
                break;
                
            case 7:
                printf("Size of stack: %d\n", getSize(stack));
                break;
                
            case 8:
                clearStack(stack);
                break;
                
            case 9:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 9);
    
    freeStack(stack);
    return 0;
} 