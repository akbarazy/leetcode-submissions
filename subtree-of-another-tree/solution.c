#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

bool isSameTree(struct TreeNode* root, struct TreeNode* subRoot) {
    if (root == NULL && subRoot == NULL) {
        return true;
    }

    if (
        (root == NULL || subRoot == NULL) ||
        root->val != subRoot->val
    ) {
        return false;
    }

    return isSameTree(root->left, subRoot->left) && isSameTree(root->right, subRoot->right);
}

bool isSubtree(struct TreeNode* root, struct TreeNode* subRoot) {
    if (subRoot == NULL) {
        return true;
    }

    if (root == NULL) {
        return false;
    }

    if (isSameTree(root, subRoot)) {
        return true;
    }
    
    return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
}