/* HSTMATCH module=EBOOT.BIN start=0x002471c4 end=0x0024747c symbol=__dt__10C_002471c4Fv lang=c++ */
/* Clone of src/sharing_main/dtor_shared_lists_002573cc.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items of both lists and gives the memory of the lists back. */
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

class B_0001f0f0 {
public:
    virtual ~B_0001f0f0();
};

class B_000577ec {
public:
    ~B_000577ec();
    char unk[4];
};

struct Effect {
    virtual ~Effect();
};

class C_002471c4 : public B_0001f0f0 {
public:
    virtual void unk08();
    virtual ~C_002471c4();
    char pad004[0xe0 - 0x4];
    B_000577ec unk0e0;        /* 0x0e0 */
    char pad0e4[0x290 - 0xe4];
    B_000577ec unk290;        /* 0x290 */
};

extern "C" {
extern int DAT_0034a744;
extern ItemVec DAT_0034a720;
extern ItemVec DAT_0034a738;
extern Effect *DAT_0034a748;
void FUN_00053718(void *item, int flag);
}

C_002471c4::~C_002471c4()
{
    if (--DAT_0034a744 == 0) {
        {
            unsigned i = 0;
            if (DAT_0034a720.size != 0) {
                do {
                    void *p = DAT_0034a720.data[i];
                    if (p != 0) {
                        FUN_00053718(p, 1);
                        DAT_0034a720.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a720.size);
            }
            DAT_0034a720.clear();
        }
        {
            unsigned i = 0;
            if (DAT_0034a738.size != 0) {
                do {
                    void *p = DAT_0034a738.data[i];
                    if (p != 0) {
                        FUN_00053718(p, 1);
                        DAT_0034a738.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a738.size);
            }
            DAT_0034a738.clear();
        }
        ItemVec(DAT_0034a720).swap(DAT_0034a720);
        ItemVec(DAT_0034a738).swap(DAT_0034a738);
    }
    if (DAT_0034a748 != 0) {
        delete DAT_0034a748;
        DAT_0034a748 = 0;
    }
}
