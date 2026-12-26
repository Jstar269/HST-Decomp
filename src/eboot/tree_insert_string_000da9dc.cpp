/* HSTMATCH module=EBOOT.BIN start=0x000da9dc end=0x000dab30 symbol=FUN_000da9dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" {
struct Reent_000da040 { int pad[3]; void *err; };
Reent_000da040 *FUN_0000fe3c(void);
void FUN_000d9a00(...);
void FUN_0000d518(void);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *p);
void FUN_000041ec(void *dst, const void *src);
extern char DAT_002d6ad4[];
extern char DAT_002c06d4[];
}

struct String_000da040 {
    unsigned rep[3];
    short value;
};
struct Node_000da040 {
    Node_000da040 *left_;
    Node_000da040 *right_;
    unsigned parent_;
    String_000da040 value_;
    void set_parent(Node_000da040 *p) { parent_ = (unsigned)p | (parent_ & 1); }
};
extern "C" void FUN_0006445c(Node_000da040 *x, Node_000da040 *root);

struct Alloc_000da040 {
    Node_000da040 *allocate(unsigned n)
    {
        Node_000da040 *p = (Node_000da040 *)FUN_00000bcc(n * sizeof(Node_000da040));
        if (p == 0) {
            FUN_000d9a00(FUN_0000fe3c()->err, DAT_002c06d4);
            FUN_0000d518();
        }
        return p;
    }
    void deallocate(Node_000da040 *p) { FUN_00000a00(p); }
};

struct Holder_000da040 {
    Alloc_000da040 *a_;
    Node_000da040 *p_;
    Holder_000da040(Alloc_000da040 &a, Node_000da040 *p) : a_(&a), p_(p) {}
    ~Holder_000da040() { if (p_) a_->deallocate(p_); }
    Node_000da040 *get() const { return p_; }
    Node_000da040 *release() { Node_000da040 *t = p_; p_ = 0; return t; }
};

struct Tree_000da040 {
    unsigned size_;
    union { Node_000da040 *root_; Alloc_000da040 allocator_; };
    Node_000da040 *x8_;
    Node_000da040 *leftmost_;
    Alloc_000da040 &alloc() { return allocator_; }
};

extern "C" Node_000da040 *FUN_000da9dc(Tree_000da040 *t, Node_000da040 *parent, bool left, bool leftmost,
                                       const String_000da040 &v)
{
    if (t->size_ == 0xffffffff) {
        FUN_000d9a00(FUN_0000fe3c()->err, DAT_002d6ad4);
        FUN_0000d518();
    }
    Alloc_000da040 &a = t->alloc();
    Holder_000da040 h(a, a.allocate(1));
    String_000da040 *q = &h.get()->value_;
    if (q) {
        FUN_000041ec(q->rep, v.rep);
        q->value = v.value;
    }
    Node_000da040 *n = h.release();
    n->left_ = n->right_ = 0;
    n->set_parent(parent);
    if (left)
        parent->left_ = n;
    else
        parent->right_ = n;
    ++t->size_;
    FUN_0006445c(n, t->root_);
    if (leftmost)
        t->leftmost_ = n;
    return n;
}
