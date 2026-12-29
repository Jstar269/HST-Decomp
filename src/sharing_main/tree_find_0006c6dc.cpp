/* HSTMATCH module=hstp_trans_main.prx start=0x0006c6dc end=0x0006c73c symbol=FUN_0006c6dc lang=c++ */
/* Clone of src/eboot/tree_find_0006b0f4.cpp (hstclone.py tag r25b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the tree is the shared type: its first word is the size, not the leftmost node; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#define HST_SHARING_MAIN
#include "hst/int_tree.h"

struct TreeIterator {
    TreeNode *node;
    TreeIterator() {}
    TreeIterator(TreeNode *n) : node(n) {}
};

/* Finds the node with the key; gives the end node when there is none. */
extern "C" TreeIterator FUN_0006c6dc(IntTree *tree, const int *key)
{
    TreeNode *x = tree->root;
    TreeNode *y = tree->End();
    while (x != 0) {
        if (!(x->value.key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == tree->End() || *key < y->value.key) {
        return TreeIterator(tree->End());
    }
    return TreeIterator(y);
}
