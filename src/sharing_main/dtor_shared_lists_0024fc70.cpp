/* HSTMATCH module=hstp_trans_main.prx start=0x0024fc70 end=0x0024ffa0 symbol=__dt__10C_0024fc70Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items of three lists and gives the memory of the lists back. */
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

class V_000b75e8 {
public:
    void * *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_000b75e8();
};

struct SpriteVec;
extern "C" void FUN_00256484(SpriteVec *, void * *first, void * *last, Forward);

struct SpriteVec : V_000b75e8 {
    void * *begin() const { return data; }
    void * *end() const { return data + size; }
    void trim() { shrink(size, Alloc()); }
    void clear() { trim(); }
    SpriteVec(const SpriteVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_00256484(this, o.begin(), o.end(), f); }
    void swap(SpriteVec &o) { Swap(cap, o.cap); Swap(data, o.data); Swap(size, o.size); }
};

struct Name { unsigned flags; int size; char *text; };

class V_0024e758 {
public:
    Name *data;
    unsigned size;
    unsigned cap;
    void shrink(int n, Alloc) { size -= n; }
    ~V_0024e758();
};

struct NameVec;
extern "C" void FUN_0024e6dc(NameVec *v, int n, Alloc);
extern "C" void FUN_00256530(NameVec *, Name *first, Name *last, Forward);

struct NameVec : V_0024e758 {
    Name *begin() const { return data; }
    Name *end() const { return data + size; }
    void clear() { Drop(size); }
    void Drop(int n) { FUN_0024e6dc(this, n, Alloc()); }
    NameVec(const NameVec &o) { data = 0; size = 0; cap = 0; Forward f; FUN_00256530(this, o.begin(), o.end(), f); }
    void swap(NameVec &o) { Swap(cap, o.cap); Swap(data, o.data); Swap(size, o.size); }
};

class B_0001ed28 {
public:
    virtual ~B_0001ed28();
};

class B_000577ec {
public:
    ~B_000577ec();
    char unk[4];
};

class V_00147fbc {
public:
    ~V_00147fbc();
    void *data;
};

struct EntryList : V_00147fbc {
    ~EntryList() {}
};

struct Entries : EntryList {
    ~Entries() {}
};

class C_0024fc70 : public B_0001ed28 {
public:
    virtual void unk08();
    virtual ~C_0024fc70();
    char pad004[0x60 - 0x4];
    B_000577ec unk060;        /* 0x060 */
    char pad064[0x2a0 - 0x64];
    Entries unk2a0;        /* 0x2a0 */
};

extern "C" {
extern int DAT_003f3a3c;
extern ItemVec DAT_003f3a00;
extern SpriteVec DAT_003f3a18;
extern NameVec DAT_003f3a30;
void FUN_000541d8(void *item, int flag);
void FUN_000569f4(void *sprite, int flag);
}

C_0024fc70::~C_0024fc70()
{
    if (--DAT_003f3a3c <= 0) {
        {
            unsigned i = 0;
            if (DAT_003f3a00.size != 0) {
                do {
                    void *p = DAT_003f3a00.data[i];
                    if (p != 0) {
                        FUN_000541d8(p, 1);
                        DAT_003f3a00.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3a00.size);
            }
            DAT_003f3a00.clear();
            ItemVec(DAT_003f3a00).swap(DAT_003f3a00);
        }
        {
            unsigned i = 0;
            if (DAT_003f3a18.size != 0) {
                do {
                    void *p = DAT_003f3a18.data[i];
                    if (p != 0) {
                        FUN_000569f4(p, 1);
                        DAT_003f3a18.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3a18.size);
            }
            DAT_003f3a18.clear();
            SpriteVec(DAT_003f3a18).swap(DAT_003f3a18);
        }
        DAT_003f3a30.clear();
        NameVec(DAT_003f3a30).swap(DAT_003f3a30);
    }
}
