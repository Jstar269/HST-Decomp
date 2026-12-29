/* HSTMATCH module=EBOOT.BIN start=0x0006b6f8 end=0x0006b888 symbol=FUN_0006b6f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); corrected by an AI agent (Claude Code, claude-opus-5-6): the tree and its helpers are in one shared header; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/int_tree.h"

#pragma inline_depth(8)

extern "C" {
void FUN_0006bd24(IntTree *tree, TreeNode *parent, const TreeNode *source, bool left); /* copies a subtree */
void FUN_0006c894(IntTree *tree, IntTree *other);                                     /* swap */
}

/* Replaces the tree by a copy of the other one: copies the root, then both subtrees, swaps the copy in and frees the old nodes. */
extern "C" void FUN_0006b6f8(IntTree *tree, const IntTree *other)
{
    if (other->root) {
        TreeAllocator &a = tree->Allocator();
        TreeNode *p = a.Allocate(1);
        NodeHolder h(a, p);
        a.Construct(&p->value, other->root->value);
        IntTree copy(tree->less);
        h->left = h->right = 0;
        h->SetParent(copy.End());
        h->SetBlack(other->root->IsBlack());
        TreeNode *n = h.Release();
        copy.size = 1;
        copy.root = n;
        copy.leftmost = n;
        if (other->root->right)
            FUN_0006bd24(&copy, n, other->root, false);
        if (other->root->left)
            FUN_0006bd24(&copy, copy.root, other->root, true);
        FUN_0006c894(tree, &copy);
    }
}
