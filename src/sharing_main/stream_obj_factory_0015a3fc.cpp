/* HSTMATCH module=hstp_trans_main.prx start=0x0015a3fc end=0x0015a5e0 symbol=FUN_0015a3fc lang=c++ rodata=0x002d1e30 */
/* Reconstruction by an AI agent: port of stream_obj_factory_0014e4a8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003834cc[];
extern const char DAT_003834f8[];
extern const char DAT_0038350c[];
extern "C" void FUN_00157280(const char *, ...);
/* Element factory: builds the element object for a type code read from the stream (cases 1/2 a 4-byte word
   read as int or float, case 3 an object holding a packed 4/12-bit halfword, 4..15 no payload); the caller is
   the container reader 0x14df40. The vtable pointers are written explicitly (base 0x308460 first, then the
   derived one), as the inlined constructors do.
   Matching idioms: C++ `new` with inline constructors (the C spelling of the same stores gives other branch
   fills); case 3 is initialised through an inline helper that takes the raw allocation as `void *` and converts
   it to a local, which keeps the allocation result in v0 for the first stores and the object in s1 after the
   calls (a constructor or a same-type copy is coalesced into one register). */
struct Stream {
    char *cur;
};

extern "C" {
int FUN_0015b028(Stream *s);            /* read a 4-byte word */
float FUN_0015b014(Stream *s);          /* read a 4-byte float */
unsigned short FUN_0015b050(Stream *s); /* read a halfword */
extern char DAT_003b172c[], DAT_003b16bc[], DAT_003b1710[], DAT_003b16d8[], DAT_003b16f4[], DAT_003b1584[];
}

union Word {
    int i;
    float f;
};

struct Elem {
    void *vt;
    int type;
    Elem(int t) { vt = DAT_003b172c; type = t; }
};

struct WordElem : Elem {
    Word value;
    WordElem(int t, Word v) : Elem(t) { vt = DAT_003b16bc; value = v; }
};

struct Field {
    void *vt;
    unsigned char flag;
    Field() { vt = DAT_003b16d8; flag = 0; }
};

struct PackedField : Field {
    int hi;
    int lo;
    PackedField(Stream *s)
    {
        unsigned short h;
        vt = DAT_003b16f4;
        h = FUN_0015b050(s);
        hi = (h >> 12) & 0xf;
        lo = h & 0xfff;
    }
};

struct FieldElem {
    void *vt;
    int type;
    PackedField *field;
};

static inline FieldElem *InitFieldElem(void *mem, int t, Stream *s)
{
    FieldElem *self = (FieldElem *)mem;
    self->vt = DAT_003b172c;
    self->type = t;
    self->vt = DAT_003b1710;
    if (!(FUN_0015b050(s) == 5)) { FUN_00157280(DAT_003834cc, DAT_003834f8, DAT_0038350c, 103); for (;;) {} }
    self->field = new PackedField(s);
    return self;
}

struct EmptyElem : Elem {
    EmptyElem(int t) : Elem(t) { vt = DAT_003b1584; }
};

extern "C" void *FUN_0015a3fc(void *self, int type, Stream *s)
{
    void *r = 0;
    switch (type) {
    case 1: {
        Word v;
        v.i = FUN_0015b028(s);
        r = new WordElem(type, v);
        break;
    }
    case 2: {
        Word v;
        v.f = FUN_0015b014(s);
        r = new WordElem(type, v);
        break;
    }
    case 3: {
        void *p = operator new(12);
        if (p != 0)
            p = InitFieldElem(p, type, s);
        r = p;
        break;
    }
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        r = new EmptyElem(type);
        break;
    }
    return r;
}
