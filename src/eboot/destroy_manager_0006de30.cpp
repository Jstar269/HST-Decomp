/* HSTMATCH module=EBOOT.BIN start=0x0006de30 end=0x0006df50 symbol=FUN_0006de30 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_0006e978(void *p);
extern "C" void FUN_0006eb04(void *p, int flag);

struct Elem {
    virtual ~Elem();
};

struct Sub12 {
    void *p;
    void Reset() { FUN_0006e978(this); }
    ~Sub12() { FUN_0006e978(this); }
};

struct Base {
    ~Base() { FUN_0006eb04(this, 0); }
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

extern "C" Cont *DAT_00331c2c;

extern "C" void FUN_0006de30(void)
{
    if (DAT_00331c2c != 0) {
        FUN_0006e978(&DAT_00331c2c->sub);
        It first = DAT_00331c2c->begin();
        for (; first != DAT_00331c2c->end(); ++first) {
            if (*first != 0) {
                delete *first;
                *first = 0;
            }
        }
        ((Cont2 *)DAT_00331c2c)->size -= DAT_00331c2c->size;
    }
    if (DAT_00331c2c != 0) {
        delete DAT_00331c2c;
        DAT_00331c2c = 0;
    }
}
