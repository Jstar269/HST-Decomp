/* HSTMATCH module=EBOOT.BIN start=0x0006b6f8 end=0x0006b888 symbol=FUN_0006b6f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Replaces a red-black tree by a copy of another one: copies the root, then both subtrees, swaps the copy in and
   frees the old nodes. */
#pragma inline_depth(8)
#include "hst/vec_reserve.h"

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...); /* fprintf */
void FUN_00000a00(void *p);                              /* operator delete */
extern char DAT_002bc6dc[];                              /* "Memory allocation failure" */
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
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002bc6dc);
            FUN_0000d518();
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
struct Less {
    char unused;
};
struct Tree;
extern "C" {
void FUN_0006bd24(Tree *tree, Node *parent, const Node *source, bool left); /* copies a subtree */
void FUN_0006c500(Tree *tree, Node *node);                                  /* destroys a subtree */
void FUN_0006c894(Tree *tree, Tree *other);                                 /* swap */
}
struct Tree {
    unsigned size_;
    Node *root_;
    Less less_;
    Node *leftmost_;
    Alloc &alloc() { return *(Alloc *)&root_; }
    Node *end_node() { return (Node *)&root_; }
    Tree(const Less &less) : size_(0), root_(0), less_(less), leftmost_(end_node()) {}
    ~Tree() { if (root_) FUN_0006c500(this, root_); }
};


extern "C" void FUN_0006b6f8(Tree *tree, const Tree *other)
{
    if (other->root_) {
        Alloc &a = tree->alloc();
        Node *p = a.allocate(1);
        Holder h(a, p);
        a.construct(&p->value_, other->root_->value_);
        Tree copy(tree->less_);
        h->left_ = h->right_ = 0;
        h->set_parent(copy.end_node());
        h->set_black(other->root_->is_black());
        Node *n = h.release();
        copy.size_ = 1;
        copy.root_ = n;
        copy.leftmost_ = n;
        if (other->root_->right_)
            FUN_0006bd24(&copy, n, other->root_, false);
        if (other->root_->left_)
            FUN_0006bd24(&copy, copy.root_, other->root_, true);
        FUN_0006c894(tree, &copy);
    }
}
