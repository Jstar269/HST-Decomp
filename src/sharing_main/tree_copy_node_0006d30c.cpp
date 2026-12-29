/* HSTMATCH module=hstp_trans_main.prx start=0x0006d30c end=0x0006d4bc symbol=FUN_0006d30c lang=c++ */
/* Clone of src/eboot/tree_copy_node_0006bd24.cpp: addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the tree and its helpers are in one shared header: the word at 8 is the comparison; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#define HST_SHARING_MAIN
#include "hst/int_tree.h"

#pragma inline_depth(8)

/* Copies a node of the tree below the given parent, then its two subtrees. */
extern "C" void FUN_0006d30c(IntTree *tree, TreeNode *parent, const TreeNode *source, bool left)
{
    TreeAllocator &a = tree->Allocator();
    NodeHolder h(a, a.Allocate(1));
    h->left = h->right = 0;
    h->SetParent(parent);
    if (left) {
        a.Construct(&h->value, source->left->value);
        TreeNode *n = h.Release();
        tree->leftmost = n;
        parent->left = n;
        source = source->left;
        parent = n;
    } else {
        a.Construct(&h->value, source->right->value);
        TreeNode *n = h.Release();
        parent->right = n;
        source = source->right;
        parent = n;
    }
    parent->SetBlack(source->IsBlack());
    ++tree->size;
    if (source->right)
        FUN_0006d30c(tree, parent, source, false);
    if (source->left)
        FUN_0006d30c(tree, parent, source, true);
}
