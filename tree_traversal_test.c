#include <stdio.h>
#include "tree_traversal.c"

int main() {
    struct TreeNode* root = createSampleTree();
    printf("Test: Recursive Traversals\n");
    printf("Inorder: ");
    inorderRecursive(root);
    printf("\nPreorder: ");
    preorderRecursive(root);
    printf("\nPostorder: ");
    postorderRecursive(root);
    printf("\n");

    printf("Test: Non-Recursive Traversals\n");
    inorderNonRecursive(root);
    preorderNonRecursive(root);
    postorderNonRecursive(root);

    freeTree(root);
    return 0;
} 