#include <stdio.h>
#include <stdlib.h>

// Structure for AVL tree node
struct AVLNode {
    int data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
};

// Function to get height of a node
int getHeight(struct AVLNode* node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

// Function to get balance factor of a node
int getBalance(struct AVLNode* node) {
    if (node == NULL) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

// Function to get maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Function to create a new AVL node
struct AVLNode* createAVLNode(int data) {
    struct AVLNode* newNode = (struct AVLNode*)malloc(sizeof(struct AVLNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;
    return newNode;
}

// Function to perform right rotation
struct AVLNode* rightRotate(struct AVLNode* y) {
    struct AVLNode* x = y->left;
    struct AVLNode* T2 = x->right;
    
    // Perform rotation
    x->right = y;
    y->left = T2;
    
    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    
    return x;
}

// Function to perform left rotation
struct AVLNode* leftRotate(struct AVLNode* x) {
    struct AVLNode* y = x->right;
    struct AVLNode* T2 = y->left;
    
    // Perform rotation
    y->left = x;
    x->right = T2;
    
    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    
    return y;
}

// Function to insert a node in AVL tree
struct AVLNode* insertAVL(struct AVLNode* root, int data) {
    // Perform normal BST insertion
    if (root == NULL) {
        return createAVLNode(data);
    }
    
    if (data < root->data) {
        root->left = insertAVL(root->left, data);
    } else if (data > root->data) {
        root->right = insertAVL(root->right, data);
    } else {
        printf("Duplicate value %d not inserted!\n", data);
        return root;
    }
    
    // Update height of current node
    root->height = max(getHeight(root->left), getHeight(root->right)) + 1;
    
    // Get balance factor
    int balance = getBalance(root);
    
    // Left Left Case
    if (balance > 1 && data < root->left->data) {
        return rightRotate(root);
    }
    
    // Right Right Case
    if (balance < -1 && data > root->right->data) {
        return leftRotate(root);
    }
    
    // Left Right Case
    if (balance > 1 && data > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    
    // Right Left Case
    if (balance < -1 && data < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    
    return root;
}

// Function to find the minimum value node
struct AVLNode* findMin(struct AVLNode* root) {
    if (root == NULL || root->left == NULL) {
        return root;
    }
    return findMin(root->left);
}

// Function to delete a node from AVL tree
struct AVLNode* deleteAVL(struct AVLNode* root, int data) {
    if (root == NULL) {
        printf("Value %d not found in tree!\n", data);
        return NULL;
    }
    
    if (data < root->data) {
        root->left = deleteAVL(root->left, data);
    } else if (data > root->data) {
        root->right = deleteAVL(root->right, data);
    } else {
        // Node to be deleted found
        
        // Case 1: Node with only one child or no child
        if (root->left == NULL) {
            struct AVLNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct AVLNode* temp = root->left;
            free(root);
            return temp;
        }
        
        // Case 2: Node with two children
        struct AVLNode* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteAVL(root->right, temp->data);
    }
    
    // If tree had only one node then return
    if (root == NULL) {
        return root;
    }
    
    // Update height of current node
    root->height = max(getHeight(root->left), getHeight(root->right)) + 1;
    
    // Get balance factor
    int balance = getBalance(root);
    
    // Left Left Case
    if (balance > 1 && getBalance(root->left) >= 0) {
        return rightRotate(root);
    }
    
    // Left Right Case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    
    // Right Right Case
    if (balance < -1 && getBalance(root->right) <= 0) {
        return leftRotate(root);
    }
    
    // Right Left Case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    
    return root;
}

// Function to search for a value in AVL tree
struct AVLNode* searchAVL(struct AVLNode* root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }
    
    if (data < root->data) {
        return searchAVL(root->left, data);
    }
    
    return searchAVL(root->right, data);
}

// Function to check if a value exists in AVL tree
int existsInAVL(struct AVLNode* root, int data) {
    return searchAVL(root, data) != NULL;
}

// Function to count nodes in AVL tree
int countNodes(struct AVLNode* root) {
    if (root == NULL) {
        return 0;
    }
    
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Traversal functions
void inorderTraversal(struct AVLNode* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

void preorderTraversal(struct AVLNode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorderTraversal(root->left);
        preorderTraversal(root->right);
    }
}

void postorderTraversal(struct AVLNode* root) {
    if (root != NULL) {
        postorderTraversal(root->left);
        postorderTraversal(root->right);
        printf("%d ", root->data);
    }
}

// Function to display tree structure
void displayTree(struct AVLNode* root, int space) {
    if (root == NULL) {
        return;
    }
    
    space += 10;
    displayTree(root->right, space);
    
    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    printf("%d (h=%d)\n", root->data, root->height);
    
    displayTree(root->left, space);
}

// Function to free the AVL tree
void freeAVL(struct AVLNode* root) {
    if (root != NULL) {
        freeAVL(root->left);
        freeAVL(root->right);
        free(root);
    }
}

// Function to create a sample AVL tree
struct AVLNode* createSampleAVL() {
    struct AVLNode* root = NULL;
    int values[] = {10, 20, 30, 40, 50, 25, 35, 45, 55, 15, 5, 60, 70, 80, 90};
    int n = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < n; i++) {
        root = insertAVL(root, values[i]);
    }
    
    return root;
}

int main() {
    struct AVLNode* root = NULL;
    int choice, data;
    
    printf("=== AVL Tree Implementation ===\n");
    
    do {
        printf("\n1. Create sample AVL tree\n");
        printf("2. Insert node\n");
        printf("3. Delete node\n");
        printf("4. Search node\n");
        printf("5. Display tree\n");
        printf("6. Traversals\n");
        printf("7. Tree statistics\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                root = createSampleAVL();
                printf("Sample AVL tree created!\n");
                break;
                
            case 2:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                root = insertAVL(root, data);
                printf("Node inserted!\n");
                break;
                
            case 3:
                printf("Enter data to delete: ");
                scanf("%d", &data);
                root = deleteAVL(root, data);
                break;
                
            case 4:
                printf("Enter data to search: ");
                scanf("%d", &data);
                if (existsInAVL(root, data)) {
                    printf("Value %d found in AVL tree!\n", data);
                } else {
                    printf("Value %d not found in AVL tree!\n", data);
                }
                break;
                
            case 5:
                if (root == NULL) {
                    printf("AVL tree is empty!\n");
                } else {
                    printf("AVL Tree Structure:\n");
                    displayTree(root, 0);
                }
                break;
                
            case 6:
                if (root == NULL) {
                    printf("AVL tree is empty!\n");
                } else {
                    printf("Inorder traversal: ");
                    inorderTraversal(root);
                    printf("\n");
                    printf("Preorder traversal: ");
                    preorderTraversal(root);
                    printf("\n");
                    printf("Postorder traversal: ");
                    postorderTraversal(root);
                    printf("\n");
                }
                break;
                
            case 7:
                if (root == NULL) {
                    printf("AVL tree is empty!\n");
                } else {
                    printf("Tree Statistics:\n");
                    printf("  Height: %d\n", root->height);
                    printf("  Total nodes: %d\n", countNodes(root));
                    printf("  Balance factor: %d\n", getBalance(root));
                }
                break;
                
            case 8:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 8);
    
    freeAVL(root);
    return 0;
} 