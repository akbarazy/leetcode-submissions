#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

int depth(struct TreeNode* root, bool *balanced) {
    if (root == NULL) {
        return 0;
    }

    int left = depth(root->left, balanced);
    int right = depth(root->right, balanced);
    int difference = left > right ? left - right : right - left;

    if (*balanced && difference > 1) {
        *balanced = false;
    }

    return (left > right ? left : right) + 1;
}

bool isBalanced(struct TreeNode* root) {
    if (root == NULL) {
        return true;
    }

    bool balanced = true;
    depth(root, &balanced);
    return balanced;
}