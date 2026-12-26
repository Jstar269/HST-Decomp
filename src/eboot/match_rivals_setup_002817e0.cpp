/* HSTMATCH module=EBOOT.BIN start=0x002817e0 end=0x002821a0 symbol=FUN_002817e0 lang=c++ helpers=FUN_002803d8@0x002803d8-0x00280404 data=0x002fe950 */
/* Reconstruction by an AI agent from the disassembly, record types after sync_player_profile_00195bb0.cpp and setup_record_state_002045e8.cpp; exact match verified; names and types await human review. */
/* Adhoc_matching.cpp (release build): in mode 3 pick the two rivals of the match, fill their slots from the character
   table and, when the flag at 0x3417be is set, build them as renamed copies ("Npc_998_%02d", "Npc_999_%02d"); then
   give both slots the strength that belongs to the option bits. */
#include "hst/rival_chara.h"

struct S_00097b2c : public CharaRec {
    S_00097b2c();
    S_00097b2c(const S_00097b2c &);
    S_00097b2c &operator=(const S_00097b2c &);
};

struct S_002045e8;
extern "C" void FUN_000d7e70(S_002045e8 *s);

struct S_002045e8 : public S_00097b2c {
    FlagPair p9c;
    unsigned char b9e, b9f;
    char strength;              /* 0xa0 */
    Float4 va4;
    float fb4;
    int ib8;
    short arr_bc[6];
    S_002045e8(const S_00097b2c &rec) : S_00097b2c(rec)
    {
        p9c.a = 0;
        p9c.b = 0;
        b9e = 0;
        b9f = 0;
        strength = 0;
        FUN_000d7e70(this);
    }
    ~S_002045e8();
};

struct Slot {
    char pad00[0x18];
    S_002045e8 chara;           /* 0x18 */
    char pade0[0x40];
};

struct Matching {
    char pad00[0x70];
    int options;                /* 0x70 */
    char pad74[0x80 - 0x74];
    int mode;                   /* 0x80 */
    int stage;                  /* 0x84 */
    char pad88[0x510 - 0x88];
    Slot slots[3];              /* 0x510 */
};

struct StageRow { char strength; char pad1[3]; };

extern "C" {
extern int *DAT_0034a7f0;
extern unsigned char DAT_003417be;
extern MatchProfile DAT_00341d10;
extern StageRow DAT_002caaa8[];
void FUN_002815c4(Matching *);
void FUN_0028144c(Matching *);
int FUN_00280188(int *table, unsigned char *out, int key, int sub);
S_00097b2c *FUN_00193024(int name);
CharaRec *FUN_00193474(int id);
CharaRec *FUN_00193364(const char *name);
int FUN_000143b0(char *, const char *, ...);
void FUN_000149a8(char *dst, const char *src);
}

/* Debug log, empty in the release build (same-file static, placed by helpers=). */
extern "C" {
static void FUN_002803d8(...)
{
}
}

inline int OptionLevel(int options)
{
    if (options & 0x40000)
        return 3;
    if (options & 0x20000)
        return 2;
    if (options & 0x10000)
        return 1;
    return 0;
}

inline char StrengthOf(Matching *self)
{
    switch (OptionLevel(self->options)) {
    default:
        return DAT_002caaa8[self->stage].strength;
    case 1:
        return 0;
    case 2:
        return 14;
    case 3:
        return 29;
    }
}

extern "C" void FUN_002817e0(Matching *self)
{
    FUN_002815c4(self);
    switch (self->mode) {
    case 3: {
        unsigned char pick1;
        unsigned char pick2;
        self->slots[1].chara = S_002045e8(*FUN_00193024(FUN_00280188(DAT_0034a7f0, &pick1, self->stage, 0)));
        self->slots[1].chara.b64 = pick1;
        self->slots[2].chara = S_002045e8(*FUN_00193024(FUN_00280188(DAT_0034a7f0, &pick2, self->stage, 1)));
        self->slots[2].chara.b64 = pick2;
        if (DAT_003417be) {
            {
                CharaRec *rival = FUN_00193474(0);
                char name[256];
                FUN_000143b0(name, "Npc_998_%02d", pick1);
                FUN_002803d8("Aite1=%s\n", name);
                DAT_00341d10.set = 998;
                DAT_00341d10.number = pick1;
                FUN_000149a8(DAT_00341d10.rival1, name);
                CharaRec *copy = FUN_00193364(name);
                *copy = *rival;
                FUN_000149a8(copy->name, name);
                self->slots[1].chara = S_002045e8(*(S_00097b2c *)copy);
                self->slots[1].chara.s7d[3] = pick1;
                self->slots[1].chara.b64 = pick1;
            }
            {
                CharaRec *rival = FUN_00193474(1);
                char name[256];
                FUN_000143b0(name, "Npc_999_%02d", pick2);
                FUN_002803d8("Aite2=%s\n", name);
                DAT_00341d10.set = 999;
                DAT_00341d10.number = pick2;
                FUN_000149a8(DAT_00341d10.rival2, name);
                CharaRec *copy = FUN_00193364(name);
                *copy = *rival;
                FUN_000149a8(copy->name, name);
                self->slots[2].chara = S_002045e8(*(S_00097b2c *)copy);
                self->slots[2].chara.s7d[3] = pick2;
                self->slots[2].chara.b64 = pick2;
            }
        }
        char strength = StrengthOf(self);
        self->slots[1].chara.strength = strength;
        self->slots[2].chara.strength = strength;
        break;
    }
    case 2:
        break;
    case 1:
        break;
    case 0:
        break;
    }
    FUN_0028144c(self);
}
