/* HSTMATCH module=hstp_trans_main.prx start=0x0013dbf0 end=0x0013df58 symbol=FUN_0013dbf0 lang=c++ */
/* Clone of src/eboot/court_cleanup_001325d4.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14); exact match verified; names and types await human review. */
/* Tears the court down: deletes the two globals, the owned items and the entries of every item vector. */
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
extern void *DAT_003e95e4;
extern void *DAT_003e95ec;
void FUN_000009e4(void *);
void FUN_00210e9c(void *, int);
void FUN_0014853c(Vec *, unsigned, Tag);
void FUN_00148480(Vec *, unsigned, Tag);
void FUN_001483c4(Vec *, unsigned, Tag);
void FUN_0014c3a4(void *);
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
extern "C" void FUN_0013dbf0(Owner *self)
{
    if (DAT_003e95e4) {
        FUN_000009e4(DAT_003e95e4);
        DAT_003e95e4 = 0;
    }
    if (DAT_003e95ec) {
        FUN_000009e4(DAT_003e95ec);
        DAT_003e95ec = 0;
    }
    if (self->item) {
        delete self->item;
        self->item = 0;
    }
    if (self->extra) {
        FUN_00210e9c(self->extra, 1);
        self->extra = 0;
    }
    ClearItems(self->a);
    ClearItems(self->b);
    ClearItems(self->c);
    ClearItems(self->e);
    FUN_0014853c(&self->h, self->h.size, Tag());
    ClearItems(self->d);
    FUN_00148480(&self->g, self->g.size, Tag());
    ClearItems(self->i);
    FUN_001483c4(&self->f, self->f.size, Tag());
    FUN_0014c3a4(self->sub40);
    self->active = 0;
}
