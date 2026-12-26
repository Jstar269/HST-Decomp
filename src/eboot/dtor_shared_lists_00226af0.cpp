/* HSTMATCH module=EBOOT.BIN start=0x00226af0 end=0x00226d78 symbol=__dt__10C_00226af0Fv lang=c++ */
/* Clone of src/sharing_main/dtor_shared_lists_00236064.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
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

class C_00226af0 : public B_0001f0f0 {
public:
    virtual void unk08();
    virtual ~C_00226af0();
    char pad004[0xb0 - 0x4];
    B_000577ec unk0b0;        /* 0x0b0 */
    char pad0b4[0x260 - 0xb4];
    B_000577ec unk260;        /* 0x260 */
};

extern "C" {
extern int DAT_0034a314;
extern ItemVec DAT_0034a2f0;
extern ItemVec DAT_0034a308;
void FUN_00053718(void *item, int flag);
}

C_00226af0::~C_00226af0()
{
    if (--DAT_0034a314 == 0) {
        {
            unsigned i = 0;
            if (DAT_0034a2f0.size != 0) {
                do {
                    void *p = DAT_0034a2f0.data[i];
                    if (p != 0) {
                        FUN_00053718(p, 1);
                        DAT_0034a2f0.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a2f0.size);
            }
            DAT_0034a2f0.clear();
        }
        {
            unsigned i = 0;
            if (DAT_0034a308.size != 0) {
                do {
                    void *p = DAT_0034a308.data[i];
                    if (p != 0) {
                        FUN_00053718(p, 1);
                        DAT_0034a308.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_0034a308.size);
            }
            DAT_0034a308.clear();
        }
        ItemVec(DAT_0034a2f0).swap(DAT_0034a2f0);
        ItemVec(DAT_0034a308).swap(DAT_0034a308);
    }
}
