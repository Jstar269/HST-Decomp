/* HSTMATCH module=EBOOT.BIN start=0x00266d94 end=0x00266fd4 symbol=__dt__10C_00266d94Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: deletes the entries it owns, then the shared items, and gives the memory of the shared list back. */
#pragma exceptions off
#pragma opt_strength_reduction off

struct Alloc {};
struct Input {};
struct Forward : Input {};

template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

class V_001466dc {
public:
    void * *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_001466dc();
};

struct ItemVec;
extern "C" void FUN_0022909c(ItemVec *, void * *first, void * *last, Forward);

struct ItemVec : V_001466dc {
    void * *begin() const { return data; }
    void * *end() const { return data + size; }
    void trim() { shrink(size, Alloc()); }
    void clear() { trim(); }
    ItemVec(const ItemVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_0022909c(this, o.begin(), o.end(), f); }
    void swap(ItemVec &o) { Swap(cap, o.cap); Swap(data, o.data); Swap(size, o.size); }
};

struct Node {
    virtual ~Node();
};

struct Entry {
    char pad00[0x24];
    Node *node;               /* 0x24 */
    void *model;              /* 0x28 */
};

class V_00269310 {
public:
    Entry **data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_00269310();
};

struct EntryList : V_00269310 {
    void clear() { trim(); }
    void trim() { shrink(size, Alloc()); }
    ~EntryList() {}
};

struct Entries : EntryList {
    ~Entries() {}
};

class B_0001f0f0 {
public:
    virtual ~B_0001f0f0();
};

class C_00266d94 : public B_0001f0f0 {
public:
    virtual void unk08();
    virtual ~C_00266d94();
    char pad004[0x50 - 0x4];
    Entries entries;          /* 0x050 */
};

extern "C" {
extern ItemVec DAT_0034a7d4;
void FUN_00053718(void *item, int flag);
void FUN_0005d818(void *model, int flag);
}

C_00266d94::~C_00266d94()
{
    {
        unsigned i = 0;
        if (entries.size != 0) {
            do {
                if (entries.data[i]->node != 0) {
                    delete entries.data[i]->node;
                    entries.data[i]->node = 0;
                }
                if (entries.data[i]->model != 0) {
                    FUN_0005d818(entries.data[i]->model, 1);
                    entries.data[i]->model = 0;
                }
                if (entries.data[i] != 0) {
                    delete entries.data[i];
                    entries.data[i] = 0;
                }
                i++;
            } while (i < entries.size);
        }
        entries.clear();
    }
    unsigned i = 0;
    if (DAT_0034a7d4.size != 0) {
        do {
            void *p = DAT_0034a7d4.data[i];
            if (p != 0) {
                FUN_00053718(p, 1);
                DAT_0034a7d4.data[i] = 0;
            }
            i++;
        } while (i < DAT_0034a7d4.size);
    }
    DAT_0034a7d4.clear();
    ItemVec(DAT_0034a7d4).swap(DAT_0034a7d4);
}
