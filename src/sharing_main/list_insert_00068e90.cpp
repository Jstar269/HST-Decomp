/* HSTMATCH module=hstp_trans_main.prx start=0x00068e90 end=0x00068f7c symbol=FUN_00068e90 lang=c++ */
/* Clone of src/eboot/list_insert_0001f75c.cpp (hstclone.py tag c34): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
/* Doubly-linked list insert(pos, x) for a 4-byte value (sibling of the erase at 0x14f188): allocate a 12-byte
   node into a holder referencing the allocator (empty, at list+4), copy-construct the value through the raw
   node pointer (constructing through the holder's get() swaps s4/s5), release, link before pos, ++size and
   return the new iterator by value (hidden return pointer in a0, v0 = 0). Names provisional. */
extern "C" {
struct Reent_00068e90 { int pad[3]; void *err; };
Reent_00068e90 *FUN_0000fe3c(void);
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_0000d530(void);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *p);
extern char DAT_002cc4f8[]; /* "Memory allocation failure" */
}
inline void *operator new(unsigned, void *p) throw() { return p; }

typedef int Value_00068e90;
struct Node_00068e90 {
    Node_00068e90 *prev_;
    Node_00068e90 *next_;
    Value_00068e90 value_;
};
struct Alloc_00068e90 {
    Node_00068e90 *allocate(unsigned n)
    {
        Node_00068e90 *p = (Node_00068e90 *)FUN_00000bcc(n * sizeof(Node_00068e90));
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002cc4f8);
            FUN_0000d530();
        }
        return p;
    }
    void deallocate(Node_00068e90 *p) { FUN_00000a00(p); }
};
struct Holder_00068e90 {
    Alloc_00068e90 *a_;
    Node_00068e90 *p_;
    Holder_00068e90(Alloc_00068e90 &a, Node_00068e90 *p) : a_(&a), p_(p) {}
    ~Holder_00068e90() { if (p_) a_->deallocate(p_); }
    Node_00068e90 *release() { Node_00068e90 *t = p_; p_ = 0; return t; }
};
struct It_00068e90 {
    Node_00068e90 *node_;
    It_00068e90(Node_00068e90 *n) : node_(n) {}
};
struct List_00068e90 {
    unsigned size_;
    Node_00068e90 *head_;
    Alloc_00068e90 &alloc() { return *(Alloc_00068e90 *)&head_; }
};

extern "C" It_00068e90 FUN_00068e90(List_00068e90 *l, const It_00068e90 &pos, const Value_00068e90 &x)
{
    Alloc_00068e90 &a = l->alloc();
    Node_00068e90 *m = a.allocate(1);
    Holder_00068e90 h(a, m);
    new (&m->value_) Value_00068e90(x);
    Node_00068e90 *n = h.release();
    Node_00068e90 *p = pos.node_;
    p->prev_->next_ = n;
    n->prev_ = p->prev_;
    p->prev_ = n;
    n->next_ = p;
    ++l->size_;
    return It_00068e90(n);
}
