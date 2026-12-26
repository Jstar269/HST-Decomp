/* HSTMATCH module=EBOOT.BIN start=0x0006b0f4 end=0x0006b154 symbol=FUN_0006b0f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
struct TreeNode0006b0f4 {
    TreeNode0006b0f4 *left;
    TreeNode0006b0f4 *right;
    TreeNode0006b0f4 *parent;
    int key;
};

struct Tree0006b0f4 {
    TreeNode0006b0f4 *leftmost;
    TreeNode0006b0f4 *root;
    TreeNode0006b0f4 *end() { return reinterpret_cast<TreeNode0006b0f4 *>(&root); }
};

struct TreeIter0006b0f4 {
    TreeNode0006b0f4 *node;
    TreeIter0006b0f4() {}
    TreeIter0006b0f4(TreeNode0006b0f4 *n) : node(n) {}
};

extern "C" TreeIter0006b0f4 FUN_0006b0f4(Tree0006b0f4 *tree, const int *key)
{
    TreeNode0006b0f4 *x = tree->root;
    TreeNode0006b0f4 *y = tree->end();
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == tree->end() || *key < y->key) {
        return TreeIter0006b0f4(tree->end());
    }
    return TreeIter0006b0f4(y);
}
