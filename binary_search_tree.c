#include <stdio.h>
#include <stdlib.h>

// Structure for BST node
struct BSTNode {
    int data;
    struct BSTNode* left;
    struct BSTNode* right;
};

// Function to create a new BST node
struct BSTNode* createBSTNode(int data) {
    struct BSTNode* newNode = (struct BSTNode*)malloc(sizeof(struct BSTNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a node in BST
struct BSTNode* insertBST(struct BSTNode* root, int data) {
    if (root == NULL) {
        return createBSTNode(data);
    }
    
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    } else {
        printf("Duplicate value %d not inserted!\n", data);
    }
    
    return root;
}

// Function to find the minimum value node
struct BSTNode* findMin(struct BSTNode* root) {
    if (root == NULL || root->left == NULL) {
        return root;
    }
    return findMin(root->left);
}

// Function to find the maximum value node
struct BSTNode* findMax(struct BSTNode* root) {
    if (root == NULL || root->right == NULL) {
        return root;
    }
    return findMax(root->right);
}

// Function to delete a node from BST
struct BSTNode* deleteBST(struct BSTNode* root, int data) {
    if (root == NULL) {
        printf("Value %d not found in tree!\n", data);
        return NULL;
    }
    
    if (data < root->data) {
        root->left = deleteBST(root->left, data);
    } else if (data > root->data) {
        root->right = deleteBST(root->right, data);
    } else {
        // Node to be deleted found
        
        // Case 1: Node with only one child or no child
        if (root->left == NULL) {
            struct BSTNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct BSTNode* temp = root->left;
            free(root);
            return temp;
        }
        
        // Case 2: Node with two children
        // Get the inorder successor (smallest in right subtree)
        struct BSTNode* temp = findMin(root->right);
        
        // Copy the inorder successor's data to this node
        root->data = temp->data;
        
        // Delete the inorder successor
        root->right = deleteBST(root->right, temp->data);
    }
    
    return root;
}

// Function to search for a value in BST
struct BSTNode* searchBST(struct BSTNode* root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }
    
    if (data < root->data) {
        return searchBST(root->left, data);
    }
    
    return searchBST(root->right, data);
}

// Function to check if a value exists in BST
int existsInBST(struct BSTNode* root, int data) {
    return searchBST(root, data) != NULL;
}

// Function to get height of BST
int getHeight(struct BSTNode* root) {
    if (root == NULL) {
        return -1;
    }
    
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    
    return (leftHeight > rightHeight) ? leftHeight + 1 : rightHeight + 1;
}

// Function to count nodes in BST
int countNodes(struct BSTNode* root) {
    if (root == NULL) {
        return 0;
    }
    
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Function to count leaf nodes in BST
int countLeafNodes(struct BSTNode* root) {
    if (root == NULL) {
        return 0;
    }
    
    if (root->left == NULL && root->right == NULL) {
        return 1;
    }
    
    return countLeafNodes(root->left) + countLeafNodes(root->right);
}

// Traversal functions
void inorderTraversal(struct BSTNode* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

void preorderTraversal(struct BSTNode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorderTraversal(root->left);
        preorderTraversal(root->right);
    }
}

void postorderTraversal(struct BSTNode* root) {
    if (root != NULL) {
        postorderTraversal(root->left);
        postorderTraversal(root->right);
        printf("%d ", root->data);
    }
}

// Function to display tree structure
void displayTree(struct BSTNode* root, int space) {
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

// Function to free the BST
void freeBST(struct BSTNode* root) {
    if (root != NULL) {
        freeBST(root->left);
        freeBST(root->right);
        free(root);
    }
}

// Function to create a sample BST
struct BSTNode* createSampleBST() {
    struct BSTNode* root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85};
    int n = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < n; i++) {
        root = insertBST(root, values[i]);
    }
    
    return root;
}

int main() {
    struct BSTNode* root = NULL;
    int choice, data;
    
    printf("=== Binary Search Tree Implementation ===\n");
    
    do {
        printf("\n1. Create sample BST\n");
        printf("2. Insert node\n");
        printf("3. Delete node\n");
        printf("4. Search node\n");
        printf("5. Find minimum\n");
        printf("6. Find maximum\n");
        printf("7. Display tree\n");
        printf("8. Traversals\n");
        printf("9. Tree statistics\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                root = createSampleBST();
                printf("Sample BST created!\n");
                break;
                
            case 2:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                root = insertBST(root, data);
                printf("Node inserted!\n");
                break;
                
            case 3:
                printf("Enter data to delete: ");
                scanf("%d", &data);
                root = deleteBST(root, data);
                break;
                
            case 4:
                printf("Enter data to search: ");
                scanf("%d", &data);
                if (existsInBST(root, data)) {
                    printf("Value %d found in BST!\n", data);
                } else {
                    printf("Value %d not found in BST!\n", data);
                }
                break;
                
            case 5:
                if (root == NULL) {
                    printf("BST is empty!\n");
                } else {
                    struct BSTNode* minNode = findMin(root);
                    printf("Minimum value: %d\n", minNode->data);
                }
                break;
                
            case 6:
                if (root == NULL) {
                    printf("BST is empty!\n");
                } else {
                    struct BSTNode* maxNode = findMax(root);
                    printf("Maximum value: %d\n", maxNode->data);
                }
                break;
                
            case 7:
                if (root == NULL) {
                    printf("BST is empty!\n");
                } else {
                    printf("BST Structure:\n");
                    displayTree(root, 0);
                }
                break;
                
            case 8:
                if (root == NULL) {
                    printf("BST is empty!\n");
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
                
            case 9:
                if (root == NULL) {
                    printf("BST is empty!\n");
                } else {
                    printf("Tree Statistics:\n");
                    printf("  Height: %d\n", getHeight(root));
                    printf("  Total nodes: %d\n", countNodes(root));
                    printf("  Leaf nodes: %d\n", countLeafNodes(root));
                }
                break;
                
            case 10:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 10);
    
    freeBST(root);
    return 0;
} 