/* HSTMATCH module=hstp_trans_main.prx start=0x002573cc end=0x00257684 symbol=__dt__10C_002573ccFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items of both lists and gives the memory of the lists back. */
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

class B_0001ed28 {
public:
    virtual ~B_0001ed28();
};

class B_000577ec {
public:
    ~B_000577ec();
    char unk[4];
};

struct Effect {
    virtual ~Effect();
};

class C_002573cc : public B_0001ed28 {
public:
    virtual void unk08();
    virtual ~C_002573cc();
    char pad004[0xe0 - 0x4];
    B_000577ec unk0e0;        /* 0x0e0 */
    char pad0e4[0x290 - 0xe4];
    B_000577ec unk290;        /* 0x290 */
};

extern "C" {
extern int DAT_003f3a74;
extern ItemVec DAT_003f3a50;
extern ItemVec DAT_003f3a68;
extern Effect *DAT_003f3a78;
void FUN_000541d8(void *item, int flag);
}

C_002573cc::~C_002573cc()
{
    if (--DAT_003f3a74 == 0) {
        {
            unsigned i = 0;
            if (DAT_003f3a50.size != 0) {
                do {
                    void *p = DAT_003f3a50.data[i];
                    if (p != 0) {
                        FUN_000541d8(p, 1);
                        DAT_003f3a50.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3a50.size);
            }
            DAT_003f3a50.clear();
        }
        {
            unsigned i = 0;
            if (DAT_003f3a68.size != 0) {
                do {
                    void *p = DAT_003f3a68.data[i];
                    if (p != 0) {
                        FUN_000541d8(p, 1);
                        DAT_003f3a68.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3a68.size);
            }
            DAT_003f3a68.clear();
        }
        ItemVec(DAT_003f3a50).swap(DAT_003f3a50);
        ItemVec(DAT_003f3a68).swap(DAT_003f3a68);
    }
    if (DAT_003f3a78 != 0) {
        delete DAT_003f3a78;
        DAT_003f3a78 = 0;
    }
}
