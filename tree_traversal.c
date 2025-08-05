#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Structure for tree node
struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
};

// Structure for stack used in non-recursive traversal
struct Stack {
    struct TreeNode* data[MAX_SIZE];
    int top;
};

// Function to create a new tree node
struct TreeNode* createNode(int data) {
    struct TreeNode* newNode = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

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

// Function to push element to stack
void push(struct Stack* stack, struct TreeNode* node) {
    if (stack->top >= MAX_SIZE - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    stack->data[++stack->top] = node;
}

// Function to pop element from stack
struct TreeNode* pop(struct Stack* stack) {
    if (stack->top < 0) {
        printf("Stack Underflow!\n");
        return NULL;
    }
    return stack->data[stack->top--];
}

// Function to check if stack is empty
int isEmpty(struct Stack* stack) {
    return stack->top == -1;
}

// Function to peek at top of stack
struct TreeNode* peek(struct Stack* stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    return stack->data[stack->top];
}

// ==================== RECURSIVE TRAVERSALS ====================

// Recursive Inorder Traversal (Left -> Root -> Right)
void inorderRecursive(struct TreeNode* root) {
    if (root != NULL) {
        inorderRecursive(root->left);
        printf("%d ", root->data);
        inorderRecursive(root->right);
    }
}

// Recursive Preorder Traversal (Root -> Left -> Right)
void preorderRecursive(struct TreeNode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorderRecursive(root->left);
        preorderRecursive(root->right);
    }
}

// Recursive Postorder Traversal (Left -> Right -> Root)
void postorderRecursive(struct TreeNode* root) {
    if (root != NULL) {
        postorderRecursive(root->left);
        postorderRecursive(root->right);
        printf("%d ", root->data);
    }
}

// ==================== NON-RECURSIVE TRAVERSALS ====================

// Non-recursive Inorder Traversal using Stack
void inorderNonRecursive(struct TreeNode* root) {
    if (root == NULL) {
        printf("Tree is empty!\n");
        return;
    }
    
    struct Stack* stack = createStack();
    struct TreeNode* current = root;
    
    printf("Inorder (Non-recursive): ");
    while (current != NULL || !isEmpty(stack)) {
        // Reach the leftmost node
        while (current != NULL) {
            push(stack, current);
            current = current->left;
        }
        
        // Pop and print the current node
        current = pop(stack);
        printf("%d ", current->data);
        
        // Move to right subtree
        current = current->right;
    }
    printf("\n");
    
    free(stack);
}

// Non-recursive Preorder Traversal using Stack
void preorderNonRecursive(struct TreeNode* root) {
    if (root == NULL) {
        printf("Tree is empty!\n");
        return;
    }
    
    struct Stack* stack = createStack();
    push(stack, root);
    
    printf("Preorder (Non-recursive): ");
    while (!isEmpty(stack)) {
        struct TreeNode* current = pop(stack);
        printf("%d ", current->data);
        
        // Push right child first (so left is processed first)
        if (current->right != NULL) {
            push(stack, current->right);
        }
        if (current->left != NULL) {
            push(stack, current->left);
        }
    }
    printf("\n");
    
    free(stack);
}

// Non-recursive Postorder Traversal using Stack
void postorderNonRecursive(struct TreeNode* root) {
    if (root == NULL) {
        printf("Tree is empty!\n");
        return;
    }
    
    struct Stack* stack1 = createStack();
    struct Stack* stack2 = createStack();
    push(stack1, root);
    
    printf("Postorder (Non-recursive): ");
    while (!isEmpty(stack1)) {
        struct TreeNode* current = pop(stack1);
        push(stack2, current);
        
        if (current->left != NULL) {
            push(stack1, current->left);
        }
        if (current->right != NULL) {
            push(stack1, current->right);
        }
    }
    
    // Print elements from second stack
    while (!isEmpty(stack2)) {
        struct TreeNode* current = pop(stack2);
        printf("%d ", current->data);
    }
    printf("\n");
    
    free(stack1);
    free(stack2);
}

// ==================== TREE CREATION ====================

// Function to insert a node in BST
struct TreeNode* insertBST(struct TreeNode* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    }
    
    return root;
}

// Function to create a sample tree
struct TreeNode* createSampleTree() {
    struct TreeNode* root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85};
    int n = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < n; i++) {
        root = insertBST(root, values[i]);
    }
    
    return root;
}

// Function to create tree manually
struct TreeNode* createTreeManually() {
    struct TreeNode* root = NULL;
    int data;
    char choice;
    
    printf("Enter root value: ");
    scanf("%d", &data);
    root = createNode(data);
    
    do {
        printf("Enter value to insert (or -1 to stop): ");
        scanf("%d", &data);
        
        if (data != -1) {
            root = insertBST(root, data);
        }
    } while (data != -1);
    
    return root;
}

// Function to display tree structure (simple visualization)
void displayTree(struct TreeNode* root, int space) {
    if (root == NULL) {
        return;
    }
    
    space += 10;
    displayTree(root->right, space);
    
    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);
    
    displayTree(root->left, space);
}

// Function to free the tree
void freeTree(struct TreeNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    struct TreeNode* root = NULL;
    int choice;
    
    printf("=== Tree Traversal Methods ===\n");
    printf("1. Create sample tree\n");
    printf("2. Create tree manually\n");
    printf("3. Recursive traversals\n");
    printf("4. Non-recursive traversals\n");
    printf("5. All traversals\n");
    printf("6. Display tree structure\n");
    printf("7. Exit\n");
    
    do {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                root = createSampleTree();
                printf("Sample tree created!\n");
                break;
                
            case 2:
                root = createTreeManually();
                printf("Tree created manually!\n");
                break;
                
            case 3:
                if (root == NULL) {
                    printf("Please create a tree first!\n");
                    break;
                }
                printf("\n=== Recursive Traversals ===\n");
                printf("Inorder: ");
                inorderRecursive(root);
                printf("\n");
                printf("Preorder: ");
                preorderRecursive(root);
                printf("\n");
                printf("Postorder: ");
                postorderRecursive(root);
                printf("\n");
                break;
                
            case 4:
                if (root == NULL) {
                    printf("Please create a tree first!\n");
                    break;
                }
                printf("\n=== Non-Recursive Traversals ===\n");
                inorderNonRecursive(root);
                preorderNonRecursive(root);
                postorderNonRecursive(root);
                break;
                
            case 5:
                if (root == NULL) {
                    printf("Please create a tree first!\n");
                    break;
                }
                printf("\n=== All Traversal Methods ===\n");
                printf("Recursive:\n");
                printf("  Inorder: ");
                inorderRecursive(root);
                printf("\n");
                printf("  Preorder: ");
                preorderRecursive(root);
                printf("\n");
                printf("  Postorder: ");
                postorderRecursive(root);
                printf("\n");
                printf("Non-Recursive:\n");
                inorderNonRecursive(root);
                preorderNonRecursive(root);
                postorderNonRecursive(root);
                break;
                
            case 6:
                if (root == NULL) {
                    printf("Please create a tree first!\n");
                    break;
                }
                printf("\n=== Tree Structure ===\n");
                displayTree(root, 0);
                break;
                
            case 7:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);
    
    freeTree(root);
    return 0;
} 