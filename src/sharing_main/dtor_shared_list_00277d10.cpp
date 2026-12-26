/* HSTMATCH module=hstp_trans_main.prx start=0x00277d10 end=0x00277f50 symbol=__dt__10C_00277d10Fv lang=c++ */
/* Clone of src/eboot/dtor_shared_list_00266d94.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: deletes the entries it owns, then the shared items, and gives the memory of the shared list back. */
#pragma exceptions off
#pragma opt_strength_reduction off

struct Alloc {};
struct Input {};
struct Forward : Input {};

template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

class V_00151fc4 {
public:
    void * *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_00151fc4();
};

struct ItemVec;
extern "C" void FUN_00238610(ItemVec *, void * *first, void * *last, Forward);

struct ItemVec : V_00151fc4 {
    void * *begin() const { return data; }
    void * *end() const { return data + size; }
    void trim() { shrink(size, Alloc()); }
    void clear() { trim(); }
    ItemVec(const ItemVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_00238610(this, o.begin(), o.end(), f); }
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

class V_0027a28c {
public:
    Entry **data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_0027a28c();
};

struct EntryList : V_0027a28c {
    void clear() { trim(); }
    void trim() { shrink(size, Alloc()); }
    ~EntryList() {}
};

struct Entries : EntryList {
    ~Entries() {}
};

class B_0001ed28 {
public:
    virtual ~B_0001ed28();
};

class C_00277d10 : public B_0001ed28 {
public:
    virtual void unk08();
    virtual ~C_00277d10();
    char pad004[0x50 - 0x4];
    Entries entries;          /* 0x050 */
};

extern "C" {
extern ItemVec DAT_003f3b04;
void FUN_000541d8(void *item, int flag);
void FUN_0005e634(void *model, int flag);
}

C_00277d10::~C_00277d10()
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
                    FUN_0005e634(entries.data[i]->model, 1);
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
    if (DAT_003f3b04.size != 0) {
        do {
            void *p = DAT_003f3b04.data[i];
            if (p != 0) {
                FUN_000541d8(p, 1);
                DAT_003f3b04.data[i] = 0;
            }
            i++;
        } while (i < DAT_003f3b04.size);
    }
    DAT_003f3b04.clear();
    ItemVec(DAT_003f3b04).swap(DAT_003f3b04);
}
