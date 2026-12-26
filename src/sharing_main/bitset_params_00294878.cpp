/* HSTMATCH module=hstp_trans_main.prx start=0x00294878 end=0x00294b88 symbol=FUN_00294878 lang=c++ */
/* Reconstruction by an AI agent: port of bitset_params_00283358.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Reent {
    char pad0[0xc];
    void *err;
};

extern "C" {
extern unsigned char DAT_003eaaf0;
extern unsigned char DAT_003eaaf1;
extern unsigned char DAT_003eaaf2;
extern unsigned char DAT_003eaaf3;
extern unsigned char DAT_003eaaf4;
extern unsigned char DAT_003eaaf5;
extern unsigned char DAT_003eaaf6;
extern unsigned char DAT_003eaaf9;
extern unsigned char DAT_003eaafa;
extern int DAT_003eaafc;
extern unsigned char DAT_003eab00;
extern unsigned char DAT_003eab04;
extern unsigned char DAT_003eaf88;
extern unsigned char DAT_003eaf89;
extern unsigned char DAT_003eaf8a;
extern char DAT_003eaf8c[];
extern short DAT_003eafb0;
extern short DAT_003eaff4;
extern short DAT_003eaff6;
extern int DAT_002db078[];
extern int DAT_002db084[];
extern char DAT_002d6fe4[];
void FUN_0000d530(void);
Reent *FUN_0000fe3c(void);
void *FUN_000114c0(void *, int, int);
void FUN_002918a8(void *, const char *, ...);
}

struct Bits {
    unsigned bits;
    Bits(unsigned v) : bits(v) {}
    unsigned char count() const
    {
        unsigned x = bits;
        x = x - ((x >> 1) & 0x55555555);
        x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
        x = (x + (x >> 4)) & 0x0f0f0f0f;
        x = x + (x >> 8);
        x = x + (x >> 16);
        return (unsigned char)x;
    }
    bool test(unsigned pos) const
    {
        if (pos >= 32) {
            FUN_002918a8(FUN_0000fe3c()->err, DAT_002d6fe4);
            FUN_0000d530();
        }
        return (bits & (1 << pos)) != 0;
    }
};

struct Param {
    char pad0[0x10];
    int f10;
    char pad14[0x58 - 0x14];
    int f58;
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    unsigned f70;
    char pad74[0x4d4 - 0x74];
    int f4d4;
    int f4d8;
};

struct Tag {};

static inline void SetPair(int a, int b)
{
    DAT_003eaf88 = a;
    DAT_003eaf89 = b;
}

extern "C" void FUN_00294878(Param *p)
{
    int i;

    DAT_003eaaf0 = 0;
    DAT_003eaaf1 = 1;
    DAT_003eaaf2 = 2;
    DAT_003eaaf3 = 0;
    DAT_003eaaf9 = 0;
    DAT_003eaafa = 0;
    DAT_003eaaf6 = 1;
    DAT_003eab00 = 0;
    DAT_003eaaf0 = p->f5c;
    DAT_003eaaf1 = DAT_002db078[p->f64];
    DAT_003eaaf2 = DAT_002db084[p->f68];
    DAT_003eaaf3 = p->f6c;
    Bits b(p->f70);
    switch (b.count()) {
    case 0:
        DAT_003eaaf9 = 0;
        DAT_003eaafa = 0;
        break;
    case 1:
        for (i = 0; i < 21; i++) {
            if (b.test(i)) {
                DAT_003eaaf9 = i + 1;
                break;
            }
        }
        DAT_003eaafa = 0;
        break;
    case 2:
        for (i = 0; i < 21; i++) {
            if (b.test(i)) {
                DAT_003eaaf9 = ++i;
                break;
            }
        }
        for (; i < 21; i++) {
            if (b.test(i)) {
                DAT_003eaafa = i + 1;
                break;
            }
        }
        break;
    }
    DAT_003eab04 = p->f60;
    DAT_003eaf88 = 0;
    DAT_003eaf89 = 0;
    FUN_000114c0(DAT_003eaf8c, 0, 0x6c);
    DAT_003eaff4 = -1;
    DAT_003eaff6 = -1;
    DAT_003eafb0 = -1;
    DAT_003eaafc = p->f10;
    DAT_003eaaf5 = p->f58;
    SetPair(p->f4d4, p->f4d8);
    DAT_003eaf8a = 0;
    DAT_003eaaf4 = 0;
}
