/* HSTMATCH module=EBOOT.BIN start=0x0024b8e8 end=0x0024ba68 symbol=__dt__10C_0024b5a0Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items and gives the memory of the list back. */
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

class B_00056b98 {
public:
    ~B_00056b98();
    char unk[4];
};

class C_0024b5a0 : public B_0001f0f0 {
public:
    virtual void unk08();
    virtual ~C_0024b5a0();
    char pad004[0x50 - 0x4];
    B_00056b98 unk050;        /* 0x050 */
};

extern "C" {
extern ItemVec DAT_0034a768;
extern int DAT_0034a774;
void FUN_00053718(void *item, int flag);
}

C_0024b5a0::~C_0024b5a0()
{
    if (--DAT_0034a774 <= 0) {
        unsigned i = 0;
        if (DAT_0034a768.size != 0) {
            do {
                void *p = DAT_0034a768.data[i];
                if (p != 0) {
                    FUN_00053718(p, 1);
                    DAT_0034a768.data[i] = 0;
                }
                i++;
            } while (i < DAT_0034a768.size);
        }
        DAT_0034a768.clear();
        ItemVec(DAT_0034a768).swap(DAT_0034a768);
    }
}
