/* HSTMATCH module=EBOOT.BIN start=0x001325d4 end=0x0013293c symbol=FUN_001325d4 lang=c++ */
/* MATCH-PENDING: Court and RawVec are already owned by shared headers with incomplete field types. */
struct Alloc {};
struct Tag {};
struct Item { virtual ~Item(); };
struct Vec {
    Item **data;
    unsigned size;
    unsigned cap;
    Item *&at(unsigned i) { return data[i]; }
    unsigned count() const { return size; }
    void shrink(unsigned n, Alloc) { size -= n; }
    void clear() { unsigned n = size; shrink(n, Alloc()); }
};
struct Owner {
    char unk00[0x40];
    char sub40[0x1384 - 0x40];
    Item *item;
    void *extra;
    Vec a, b, c, d, e;
    unsigned char active;
    char unk13c9[3];
    Vec f, g, h, i;
};
extern "C" {
extern void *DAT_003402a4;
extern void *DAT_003402ac;
void FUN_000009e4(void *);
void FUN_002026cc(void *, int);
void FUN_0013cef0(Vec *, unsigned, Tag);
void FUN_0013ce34(Vec *, unsigned, Tag);
void FUN_0013cd78(Vec *, unsigned, Tag);
void FUN_00140d58(void *);
}
static inline void ClearItems(Vec &v)
{
    int index = 0;
    if (v.count() != 0) {
        do {
            if (v.at(index)) {
                delete v.at(index);
                v.at(index) = 0;
            }
            ++index;
        } while (index < v.count());
    }
    v.clear();
}
extern "C" void FUN_001325d4(Owner *self)
{
    if (DAT_003402a4) {
        FUN_000009e4(DAT_003402a4);
        DAT_003402a4 = 0;
    }
    if (DAT_003402ac) {
        FUN_000009e4(DAT_003402ac);
        DAT_003402ac = 0;
    }
    if (self->item) {
        delete self->item;
        self->item = 0;
    }
    if (self->extra) {
        FUN_002026cc(self->extra, 1);
        self->extra = 0;
    }
    ClearItems(self->a);
    ClearItems(self->b);
    ClearItems(self->c);
    ClearItems(self->e);
    FUN_0013cef0(&self->h, self->h.size, Tag());
    ClearItems(self->d);
    FUN_0013ce34(&self->g, self->g.size, Tag());
    ClearItems(self->i);
    FUN_0013cd78(&self->f, self->f.size, Tag());
    FUN_00140d58(self->sub40);
    self->active = 0;
}
// Byte-exact retry: deleted pointers are real virtual destructors, vector
// shrink uses the allocator and each bounds test goes through a const count
// accessor. A signed loop index keeps the retail recomputed offsets without a
// compiler pragma. include/hst/court.h already owns Court and RawVec, but its
// unknown pointer fields and void* data need shared-type reconciliation.
// The original draft ended at 0x0013292c; retail ends at 0x0013293c.
// near miss from lane terraflex-20261205 (unreviewed)
