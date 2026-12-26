/* HSTMATCH module=hstp_trans_main.prx start=0x0006f4cc end=0x0006f5ec symbol=FUN_0006f4cc lang=c++ */
/* Clone of src/eboot/destroy_manager_0006de30.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_00070138(void *p);
extern "C" void FUN_000702c4(void *p, int flag);

struct Elem {
    virtual ~Elem();
};

struct Sub12 {
    void *p;
    void Reset() { FUN_00070138(this); }
    ~Sub12() { FUN_00070138(this); }
};

struct Base {
    ~Base() { FUN_000702c4(this, 0); }
};

struct BaseWrap : Base {
    ~BaseWrap() {}
};

struct It {
    Elem **p;
    It(Elem **x) : p(x) {}
    It(const It &x) : p(x.p) {}
    It &operator++() { ++p; return *this; }
    Elem *&operator*() const { return *p; }
};
static inline bool operator!=(It a, It b) { return (a.p == b.p) ^ 1; }

struct Cont2 {
    Elem **data;
    int size;
};

struct Cont : BaseWrap {
    Elem **data;
    int size;
    int pad;
    Sub12 sub;
    It begin() { return It(data); }
    It end() { return It(data + size); }
    ~Cont() {}
};

extern "C" Cont *DAT_003daf6c;

extern "C" void FUN_0006f4cc(void)
{
    if (DAT_003daf6c != 0) {
        FUN_00070138(&DAT_003daf6c->sub);
        It first = DAT_003daf6c->begin();
        for (; first != DAT_003daf6c->end(); ++first) {
            if (*first != 0) {
                delete *first;
                *first = 0;
            }
        }
        ((Cont2 *)DAT_003daf6c)->size -= DAT_003daf6c->size;
    }
    if (DAT_003daf6c != 0) {
        delete DAT_003daf6c;
        DAT_003daf6c = 0;
    }
}
