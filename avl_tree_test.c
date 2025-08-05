#include <stdio.h>
#include "avl_tree.c"

int main() {
    struct AVLNode* root = NULL;
    printf("Test: Insert 10, 20, 30, 40, 50, 25\n");
    root = insertAVL(root, 10);
    root = insertAVL(root, 20);
    root = insertAVL(root, 30);
    root = insertAVL(root, 40);
    root = insertAVL(root, 50);
    root = insertAVL(root, 25);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Delete 40\n");
    root = deleteAVL(root, 40);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Search 25\n");
    printf("Found: %s\n", existsInAVL(root, 25) ? "Yes" : "No");

    printf("Test: Search 100\n");
    printf("Found: %s\n", existsInAVL(root, 100) ? "Yes" : "No");

    freeAVL(root);
    return 0;
} 