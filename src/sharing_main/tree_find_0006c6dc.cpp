/* HSTMATCH module=hstp_trans_main.prx start=0x0006c6dc end=0x0006c73c symbol=FUN_0006c6dc lang=c++ */
/* Clone of src/eboot/tree_find_0006b0f4.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct TreeNode0006c6dc {
    TreeNode0006c6dc *left;
    TreeNode0006c6dc *right;
    TreeNode0006c6dc *parent;
    int key;
};

struct Tree0006c6dc {
    TreeNode0006c6dc *leftmost;
    TreeNode0006c6dc *root;
    TreeNode0006c6dc *end() { return reinterpret_cast<TreeNode0006c6dc *>(&root); }
};

struct TreeIter0006c6dc {
    TreeNode0006c6dc *node;
    TreeIter0006c6dc() {}
    TreeIter0006c6dc(TreeNode0006c6dc *n) : node(n) {}
};

extern "C" TreeIter0006c6dc FUN_0006c6dc(Tree0006c6dc *tree, const int *key)
{
    TreeNode0006c6dc *x = tree->root;
    TreeNode0006c6dc *y = tree->end();
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == tree->end() || *key < y->key) {
        return TreeIter0006c6dc(tree->end());
    }
    return TreeIter0006c6dc(y);
}
