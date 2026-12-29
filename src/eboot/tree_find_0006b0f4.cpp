/* HSTMATCH module=EBOOT.BIN start=0x0006b0f4 end=0x0006b154 symbol=FUN_0006b0f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the tree is the shared type: its first word is the size, not the leftmost node; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/int_tree.h"

struct TreeIterator {
    TreeNode *node;
    TreeIterator() {}
    TreeIterator(TreeNode *n) : node(n) {}
};

/* Finds the node with the key; gives the end node when there is none. */
extern "C" TreeIterator FUN_0006b0f4(IntTree *tree, const int *key)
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
