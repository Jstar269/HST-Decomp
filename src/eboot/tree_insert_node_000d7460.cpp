/* HSTMATCH module=EBOOT.BIN start=0x000d7460 end=0x000d7608 symbol=FUN_000d7460 lang=c++ data=0x002d6838 */
/* Reconstruction by an AI agent from the disassembly (derived from src/eboot/tree_insert_node_0019695c.cpp), corrected by an AI agent (Claude Code, claude-opus-5-6): the string has the shared type of hst/short_string.h, and the value is constructed by an allocator for values; exact match verified; names and types await human review. Its string literal is defined in place and placed with data= (tools/hstdatapool.py). */
#pragma inline_depth(8)

/* MSL-style tree insert-at for a node whose 16-byte value is a short-string-optimised string (3 words, flag bit 0 = heap mode: reserve via 0x3ed4, assign range via 0x3370 with a derived empty tag) plus an int; same shape as 0x19695c (length check, 28-byte node, holder, link, ++size, rebalance 0x6445c, leftmost). */
#include "hst/vec_reserve.h"
#include "hst/short_string.h"

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_00000a00(void *p);
extern char DAT_002c0624[];
}
inline void *operator new(unsigned, void *p) throw() { return p; }

/* The value of a node: a name and a number. */
struct Value {
    ShortString name;
    int number;
    Value(const Value &other)
    {
        CopyString(&name, &other.name);
        number = other.number;
    }
};

struct Node {
    Node *left_;
    Node *right_;
    unsigned parent_;
    Value value_;
    void set_parent(Node *p) { parent_ = (unsigned)p | (parent_ & 1); }
};
extern "C" void FUN_0006445c(Node *x, Node *root);

struct Alloc {
    Node *allocate(unsigned n)
    {
        Node *p = (Node *)FUN_00000bcc(n * sizeof(Node));
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002c0624);
            FUN_0000d518();
        }
        return p;
    }
    void deallocate(Node *p) { FUN_00000a00(p); }
};

/* The allocator for the values, which the library makes from the one for the nodes. */
struct ValueAlloc {
    void construct(Value *p, const Value &v) { new (p) Value(v); }
};

struct Holder {
    Alloc *a_;
    Node *p_;
    Holder(Alloc &a, Node *p) : a_(&a), p_(p) {}
    ~Holder() { if (p_) a_->deallocate(p_); }
    Node *get() const { return p_; }
    Node *release() { Node *t = p_; p_ = 0; return t; }
};

/* The root pointer; the empty allocator is its base class, so that it takes no room in the tree. */
struct Root : Alloc {
    Node *node;
};

/* Tree header: element count, root, an unused word, leftmost node. */
struct Tree {
    unsigned size_;
    Root root_;
    Node *unk8_;
    Node *leftmost_;
};

extern "C" Node *FUN_000d7460(Tree *tree, Node *parent, bool left, bool leftmost,
                                       const Value &v)
{
    /* insert a node holding a copy of v under parent (left or right link); update leftmost, rebalance */
    if (tree->size_ == 0xffffffff) {
        FUN_0000f3e8(FUN_0000fe3c()->err, "tree::insert length error");
        FUN_0000d518();
    }
    Alloc &alloc = tree->root_;
    Holder holder(alloc, alloc.allocate(1));
    ValueAlloc().construct(&holder.get()->value_, v);
    Node *node = holder.release();
    node->left_ = node->right_ = 0;
    node->set_parent(parent);
    if (left)
        parent->left_ = node;
    else
        parent->right_ = node;
    ++tree->size_;
    FUN_0006445c(node, tree->root_.node);
    if (leftmost)
        tree->leftmost_ = node;
    return node;
}
