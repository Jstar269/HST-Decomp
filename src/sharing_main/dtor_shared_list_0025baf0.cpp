/* HSTMATCH module=hstp_trans_main.prx start=0x0025baf0 end=0x0025bc70 symbol=__dt__10C_0024b5a0Fv lang=c++ */
/* Clone of src/eboot/dtor_shared_list_0024b8e8.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Destructor: the last instance deletes the shared items and gives the memory of the list back. */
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

class B_00056b98 {
public:
    ~B_00056b98();
    char unk[4];
};

class C_0024b5a0 : public B_0001ed28 {
public:
    virtual void unk08();
    virtual ~C_0024b5a0();
    char pad004[0x50 - 0x4];
    B_00056b98 unk050;        /* 0x050 */
};

extern "C" {
extern ItemVec DAT_003f3a98;
extern int DAT_003f3aa4;
void FUN_000541d8(void *item, int flag);
}

C_0024b5a0::~C_0024b5a0()
{
    if (--DAT_003f3aa4 <= 0) {
        unsigned i = 0;
        if (DAT_003f3a98.size != 0) {
            do {
                void *p = DAT_003f3a98.data[i];
                if (p != 0) {
                    FUN_000541d8(p, 1);
                    DAT_003f3a98.data[i] = 0;
                }
                i++;
            } while (i < DAT_003f3a98.size);
        }
        DAT_003f3a98.clear();
        ItemVec(DAT_003f3a98).swap(DAT_003f3a98);
    }
}
