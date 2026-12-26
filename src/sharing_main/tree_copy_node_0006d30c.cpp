/* HSTMATCH module=hstp_trans_main.prx start=0x0006d30c end=0x0006d4bc symbol=FUN_0006d30c lang=c++ */
/* Clone of src/eboot/tree_copy_node_0006bd24.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Copies a node of a red-black tree below the given parent, then its two subtrees (library tree, 8-byte value). */
#pragma inline_depth(8)
#include "hst/vec_reserve.h"

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...); /* fprintf */
void FUN_00000a00(void *p);                              /* operator delete */
void FUN_0000d530(void);                                 /* abort */
extern char DAT_002cc584[];                              /* "Memory allocation failure" */
}
inline void *operator new(unsigned, void *p) { return p; }

struct Value {
    int key;
    int data;
    Value(const Value &o) : key(o.key), data(o.data) {}
};
struct Node {
    Node *left_;
    Node *right_;
    unsigned parent_; /* bit 0 is the colour */
    Value value_;
    void set_parent(Node *p) { parent_ = (unsigned)p | (parent_ & 1); }
    int is_black() const { return (parent_ & 1) != 0; }
    void set_black(int black) { if (black) parent_ |= 1; else parent_ &= ~1; }
};
struct Alloc {
    Node *allocate(unsigned n)
    {
        Node *p = (Node *)FUN_00000bcc(n * sizeof(Node));
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002cc584);
            FUN_0000d530();
        }
        return p;
    }
    void construct(Value *p, const Value &v) { new (p) Value(v); }
    void deallocate(Node *p) { FUN_00000a00(p); }
};
struct Holder {
    Alloc *a_;
    Node *p_;
    Holder(Alloc &a, Node *p) : a_(&a), p_(p) {}
    ~Holder() { if (p_) a_->deallocate(p_); }
    Node *get() const { return p_; }
    Node *operator->() const { return p_; }
    Node *release() { Node *t = p_; p_ = 0; return t; }
};
struct Tree {
    unsigned size_;
    Node *root_;
    Node *x8_;
    Node *leftmost_;
    Alloc &alloc() { return *(Alloc *)&root_; }
};

extern "C" void FUN_0006d30c(Tree *tree, Node *parent, const Node *source, bool left)
{
    Alloc &a = tree->alloc();
    Holder h(a, a.allocate(1));
    h->left_ = h->right_ = 0;
    h->set_parent(parent);
    if (left) {
        a.construct(&h->value_, source->left_->value_);
        Node *n = h.release();
        tree->leftmost_ = n;
        parent->left_ = n;
        source = source->left_;
        parent = n;
    } else {
        a.construct(&h->value_, source->right_->value_);
        Node *n = h.release();
        parent->right_ = n;
        source = source->right_;
        parent = n;
    }
    parent->set_black(source->is_black());
    ++tree->size_;
    if (source->right_)
        FUN_0006d30c(tree, parent, source, false);
    if (source->left_)
        FUN_0006d30c(tree, parent, source, true);
}
