/* HSTMATCH module=EBOOT.BIN start=0x0023fad8 end=0x0023fe08 symbol=__dt__10C_0023fad8Fv lang=c++ */
/* Clone of src/sharing_main/dtor_shared_lists_0024fc70.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items of three lists and gives the memory of the lists back. */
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

class V_000b42f8 {
public:
    void * *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_000b42f8();
};

struct SpriteVec;
extern "C" void FUN_0024627c(SpriteVec *, void * *first, void * *last, Forward);

struct SpriteVec : V_000b42f8 {
    void * *begin() const { return data; }
    void * *end() const { return data + size; }
    void trim() { shrink(size, Alloc()); }
    void clear() { trim(); }
    SpriteVec(const SpriteVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_0024627c(this, o.begin(), o.end(), f); }
    void swap(SpriteVec &o) { Swap(cap, o.cap); Swap(data, o.data); Swap(size, o.size); }
};

struct Name { unsigned flags; int size; char *text; };

class V_0023e5c0 {
public:
    Name *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_0023e5c0();
};

struct NameVec;
extern "C" void FUN_0023e544(NameVec *v, int n, Alloc);
extern "C" void FUN_00246328(NameVec *, Name *first, Name *last, Forward);

struct NameVec : V_0023e5c0 {
    Name *begin() const { return data; }
    Name *end() const { return data + size; }
    void clear() { Drop(size); }
    void Drop(int n) { FUN_0023e544(this, n, Alloc()); }
    NameVec(const NameVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_00246328(this, o.begin(), o.end(), f); }
    void swap(NameVec &o) { Swap(cap, o.cap); Swap(data, o.data); Swap(size, o.size); }
};

class B_0001f0f0 {
public:
    virtual ~B_0001f0f0();
};

class B_000577ec {
public:
    ~B_000577ec();
    char unk[4];
};

class V_0013c970 {
public:
    ~V_0013c970();
    void *data;
};

struct EntryList : V_0013c970 {
    ~EntryList() {}
};

struct Entries : EntryList {
    ~Entries() {}
};

class C_0023fad8 : public B_0001f0f0 {
public:
    virtual void unk08();
    virtual ~C_0023fad8();
    char pad004[0x60 - 0x4];
    B_000577ec unk060;        /* 0x060 */
    char pad064[0x2a0 - 0x64];
    Entries unk2a0;        /* 0x2a0 */
};

extern "C" {
extern int DAT_0034a70c;
extern ItemVec DAT_0034a6d0;
extern SpriteVec DAT_0034a6e8;
extern NameVec DAT_0034a700;
void FUN_00053718(void *item, int flag);
void FUN_00055e48(void *sprite, int flag);
}

C_0023fad8::~C_0023fad8()
{
    if (--DAT_0034a70c <= 0) {
        {
            unsigned i = 0;
            if (DAT_0034a6d0.size != 0) {
                do {
                    void *p = DAT_0034a6d0.data[i];
                    if (p != 0) {
                        FUN_00053718(p, 1);
                        DAT_0034a6d0.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a6d0.size);
            }
            DAT_0034a6d0.clear();
            ItemVec(DAT_0034a6d0).swap(DAT_0034a6d0);
        }
        {
            unsigned i = 0;
            if (DAT_0034a6e8.size != 0) {
                do {
                    void *p = DAT_0034a6e8.data[i];
                    if (p != 0) {
                        FUN_00055e48(p, 1);
                        DAT_0034a6e8.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a6e8.size);
            }
            DAT_0034a6e8.clear();
            SpriteVec(DAT_0034a6e8).swap(DAT_0034a6e8);
        }
        DAT_0034a700.clear();
        NameVec(DAT_0034a700).swap(DAT_0034a700);
    }
}
