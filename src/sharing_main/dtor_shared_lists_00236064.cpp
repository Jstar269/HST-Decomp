/* HSTMATCH module=hstp_trans_main.prx start=0x00236064 end=0x002362ec symbol=__dt__10C_00236064Fv lang=c++ */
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

class C_00236064 : public B_0001ed28 {
public:
    virtual void unk08();
    virtual ~C_00236064();
    char pad004[0xb0 - 0x4];
    B_000577ec unk0b0;        /* 0x0b0 */
    char pad0b4[0x260 - 0xb4];
    B_000577ec unk260;        /* 0x260 */
};

extern "C" {
extern int DAT_003f3644;
extern ItemVec DAT_003f3620;
extern ItemVec DAT_003f3638;
void FUN_000541d8(void *item, int flag);
}

C_00236064::~C_00236064()
{
    if (--DAT_003f3644 == 0) {
        {
            unsigned i = 0;
            if (DAT_003f3620.size != 0) {
                do {
                    void *p = DAT_003f3620.data[i];
                    if (p != 0) {
                        FUN_000541d8(p, 1);
                        DAT_003f3620.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3620.size);
            }
            DAT_003f3620.clear();
        }
        {
            unsigned i = 0;
            if (DAT_003f3638.size != 0) {
                do {
                    void *p = DAT_003f3638.data[i];
                    if (p != 0) {
                        FUN_000541d8(p, 1);
                        DAT_003f3638.data[i] = 0;
                    }
                    i++;
                } while (i < DAT_003f3638.size);
            }
            DAT_003f3638.clear();
        }
        ItemVec(DAT_003f3620).swap(DAT_003f3620);
        ItemVec(DAT_003f3638).swap(DAT_003f3638);
    }
}
