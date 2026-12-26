/* HSTMATCH module=hstp_trans_main.prx start=0x002b3d2c end=0x002b40c8 symbol=FUN_002b3d2c lang=c99 */
/* Reconstruction by an AI agent: port of party_event_002a45d8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003a97cc[];
extern const char DAT_003a97f8[];
extern const char DAT_003a9828[];
extern void FUN_002aff58(const char *, ...);

struct Slot {
    unsigned char state;
    char pad[0x37];
};

struct Party {
    char pad[0x2a4];
    struct Slot slot[3];
};

struct Game {
    char pad0[0x80];
    struct Party party;
    char pad[0x86d24 - 0x80 - sizeof(struct Party)];
    unsigned char seen0;
    unsigned char seen1;
    unsigned char seen2;
};

struct Ref {
    int v;
};

struct Obj {
    char pad0[0x1b0];
    int kind;
    char pad1b4[4];
    int mode;
    int sub;
    int prev;
    char pad1c4[0x1d0 - 0x1c4];
    struct Ref *ref;
};

extern struct Game *DAT_003ea8e8;
extern const int DAT_002dc144[];
extern const int DAT_002dc170;
extern unsigned short DAT_003f341a;

extern int FUN_0023bc48(void);
extern int FUN_0023c4c8(int);
extern void FUN_0023c434(int, int);
extern void FUN_0024175c(int);
extern int FUN_0023c5e0(int);
extern void FUN_002b0e70(struct Obj *, int);
extern void FUN_002b1820(struct Obj *, int);
extern int FUN_001ce840(struct Party *);

static inline int Busy(struct Party *p, int i)
{
    return (unsigned)(p->slot[i].state - 4) < 2;
}

static inline int Once(unsigned char *f)
{
    if (*f != 0)
        return 0;
    *f = 1;
    return 1;
}

static inline int Ready(struct Obj *o)
{
    return o->kind == 5 && o->ref->v == 2;
}

static inline void SetMode(struct Obj *o, int m, int s)
{
    o->prev = o->mode;
    o->mode = m;
    o->sub = s;
}

static inline void Mark0(void)
{
    struct Game *g = DAT_003ea8e8;
    if (Busy(&g->party, 0)) {
        unsigned char *f = &g->seen0;
        if (*f == 0)
            *f = 1;
    }
}

void FUN_002b3d2c(struct Obj *o)
{
    int r = FUN_0023bc48();
    if (r < 0)
        return;
    if (!(r >= 0 && (unsigned)r < 10)) { FUN_002aff58(DAT_003a97cc, DAT_003a97f8, DAT_003a9828, 1875); for (;;) {} }
    if (FUN_0023c4c8(r) != 0) {
        if (r != 7)
            FUN_0023c434(r, 0);
        FUN_0024175c(r);
        if (FUN_0023c5e0(8) != 0) {
            FUN_002b0e70(o, 32);
            SetMode(o, DAT_002dc144[r], DAT_002dc170);
        } else {
            FUN_002b0e70(o, 33);
            SetMode(o, DAT_002dc144[r], 0);
        }
        if (r == 9) {
            struct Game *g = DAT_003ea8e8;
            if (Busy(&g->party, 0)) {
                unsigned char *f = &g->seen0;
                if (*f == 0) {
                    *f = 1;
                    o->mode = 53;
                }
            }
        }
    } else {
        struct Game *g = DAT_003ea8e8;
        struct Party *p = &g->party;
        unsigned char *f;
        if (Busy(p, 2) && *(f = &g->seen1) == 0) {
            {
                *f = 1;
                if (o->kind != 5) {
                    SetMode(o, 55, 0);
                    FUN_002b1820(o, 1);
                }
                Mark0();
            }
        }
        else if (Busy(p, 1) && *(f = &g->seen2) == 0) {
            {
                *f = 1;
                {
                    int same = DAT_003f341a == FUN_001ce840(&DAT_003ea8e8->party);
                    if (o->kind != 5) {
                        SetMode(o, same ? 51 : 52, 0);
                        FUN_002b1820(o, 1);
                    }
                }
                Mark0();
            }
        }
        else if (Busy(p, 0) && *(f = &g->seen0) == 0) {
            int ok = 1;
            if (2 < (unsigned)(o->kind - 1)) {
                if (!Ready(o))
                    ok = 0;
            }
            if (ok && o->mode == 53)
                return;
            *f = 1;
            if (o->kind != 5) {
                SetMode(o, 54, 0);
                FUN_002b1820(o, 1);
            }
        }
    }
}
