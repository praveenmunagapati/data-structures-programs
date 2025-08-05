#include <stdio.h>
#include "binary_search_tree.c"

int main() {
    struct BSTNode* root = NULL;
    printf("Test: Insert 50, 30, 70, 20, 40, 60, 80\n");
    root = insertBST(root, 50);
    root = insertBST(root, 30);
    root = insertBST(root, 70);
    root = insertBST(root, 20);
    root = insertBST(root, 40);
    root = insertBST(root, 60);
    root = insertBST(root, 80);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Delete 20\n");
    root = deleteBST(root, 20);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Delete 30\n");
    root = deleteBST(root, 30);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Delete 50\n");
    root = deleteBST(root, 50);
    inorderTraversal(root);
    printf("\n");

    printf("Test: Search 60\n");
    printf("Found: %s\n", existsInBST(root, 60) ? "Yes" : "No");

    printf("Test: Search 100\n");
    printf("Found: %s\n", existsInBST(root, 100) ? "Yes" : "No");

    freeBST(root);
    return 0;
} 