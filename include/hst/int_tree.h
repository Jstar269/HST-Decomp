/* Red-black tree of the library with an int key and a one-word value: the functions at 0x6b0f4 to 0x6c894 of EBOOT.BIN
   work on it. C++ only; names provisional. */
#ifndef HST_INT_TREE_H
#define HST_INT_TREE_H

#include "hst/lib_fail.h"

#ifdef HST_SHARING_MAIN
#define TREE_NO_MEMORY DAT_002cc584
#else
#define TREE_NO_MEMORY DAT_002bc6dc
#endif

extern "C" char TREE_NO_MEMORY[];                        /* "Memory allocation failure" */

inline void *operator new(unsigned, void *p) { return p; }

struct TreeValue {
    int key;
    int data;
    TreeValue(const TreeValue &o) : key(o.key), data(o.data) {}
};

struct TreeNode {
    TreeNode *left;              /* 0x00 */
    TreeNode *right;             /* 0x04 */
    unsigned parent;             /* 0x08 bit 0 is the colour */
    TreeValue value;             /* 0x0c */
    void SetParent(TreeNode *p) { parent = (unsigned)p | (parent & 1); }
    int IsBlack() const { return (parent & 1) != 0; }
    void SetBlack(int black) { if (black) parent |= 1; else parent &= ~1; }
};

struct TreeAllocator {
    TreeNode *Allocate(unsigned n)
    {
        TreeNode *p = (TreeNode *)FUN_00000bcc(n * sizeof(TreeNode));
        if (p == 0)
            LibFail(TREE_NO_MEMORY);
        return p;
    }
    void Construct(TreeValue *p, const TreeValue &v) { new (p) TreeValue(v); }
    void Deallocate(TreeNode *p) { FUN_00000a00(p); }
};

/* Owns a new node until it is in the tree. */
struct NodeHolder {
    TreeAllocator *allocator;
    TreeNode *node;
    NodeHolder(TreeAllocator &a, TreeNode *p) : allocator(&a), node(p) {}
    ~NodeHolder() { if (node) allocator->Deallocate(node); }
    TreeNode *operator->() const { return node; }
    TreeNode *Release() { TreeNode *t = node; node = 0; return t; }
};

struct TreeLess {
    char unused;
};

struct IntTree;
extern "C" void FUN_0006c500(IntTree *tree, TreeNode *node); /* destroys a subtree (EBOOT.BIN) */
extern "C" void FUN_0006dae8(IntTree *tree, TreeNode *node); /* the same in hstp_trans_main.prx */

struct IntTree {
    unsigned size;               /* 0x00 */
    TreeNode *root;              /* 0x04 also the left link of the end node, and the place of the empty allocator */
    TreeLess less;               /* 0x08 */
    TreeNode *leftmost;          /* 0x0c */
    TreeAllocator &Allocator() { return *(TreeAllocator *)&root; }
    TreeNode *End() { return (TreeNode *)&root; }
    IntTree() {}
    IntTree(const TreeLess &l) : size(0), root(0), less(l), leftmost(End()) {}
    ~IntTree()
    {
        if (root)
#ifdef HST_SHARING_MAIN
            FUN_0006dae8(this, root);
#else
            FUN_0006c500(this, root);
#endif
    }
};

#endif
