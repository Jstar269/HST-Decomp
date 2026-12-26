/* HSTMATCH module=hstp_trans_main.prx start=0x00292bf8 end=0x00293668 symbol=FUN_00292bf8 lang=c++ helpers=FUN_002918a8@0x002918a8-0x002918d4 data=0x003a7844 */
/* Reconstruction by an AI agent: port of match_rivals_setup_002817e0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
/* Adhoc_matching.cpp (debug build): in mode 3 pick the two rivals of the match, fill their slots from the character
   table and, when the flag at 0x3417be is set, build them as renamed copies ("Npc_998_%02d", "Npc_999_%02d"); then
   give both slots the strength that belongs to the option bits. */
#include "hst/rival_chara.h"

struct S_00099c98 : public CharaRec {
    S_00099c98();
    S_00099c98(const S_00099c98 &);
    S_00099c98 &operator=(const S_00099c98 &);
};

struct S_00212e50;
extern "C" void FUN_000dbb60(S_00212e50 *s);

struct S_00212e50 : public S_00099c98 {
    FlagPair p9c;
    unsigned char b9e, b9f;
    char strength;              /* 0xa0 */
    Float4 va4;
    float fb4;
    int ib8;
    short arr_bc[6];
    S_00212e50(const S_00099c98 &rec) : S_00099c98(rec)
    {
        p9c.a = 0;
        p9c.b = 0;
        b9e = 0;
        b9f = 0;
        strength = 0;
        FUN_000dbb60(this);
    }
    ~S_00212e50();
};

struct Slot {
    char pad00[0x18];
    S_00212e50 chara;           /* 0x18 */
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
extern int *DAT_003f3b20;
extern unsigned char DAT_003eaaf6;
extern MatchProfile DAT_003eb048;
extern StageRow DAT_002db068[];
void FUN_002929dc(Matching *);
void FUN_00292864(Matching *);
int FUN_002915fc(int *table, unsigned char *out, int key, int sub);
S_00099c98 *FUN_0019f834(int name);
CharaRec *FUN_0019fc84(int id);
CharaRec *FUN_0019fb74(const char *name);
int FUN_000143b0(char *, const char *, ...);
void FUN_000149a8(char *dst, const char *src);
}

/* Debug log, empty in the debug build (same-file static, placed by helpers=). */
extern "C" {
static void FUN_002918a8(...)
{
}
}

extern "C" char DAT_003a7734[];  /* assertion "%s" failed: file "%s", line %d */
extern "C" char DAT_003a7774[];  /* adhoc_matching.cpp */
#define HST_ASSERT(cond, text, line) \
    do { if (!(cond)) { FUN_002918a8(DAT_003a7734, text, DAT_003a7774, line); for (;;) {} } } while (0)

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
        return DAT_002db068[self->stage].strength;
    case 1:
        return 0;
    case 2:
        return 14;
    case 3:
        return 29;
    }
}

extern "C" void FUN_00292bf8(Matching *self)
{
    FUN_002929dc(self);
    switch (self->mode) {
    case 3: {
        unsigned char pick1;
        unsigned char pick2;
        self->slots[1].chara = S_00212e50(*FUN_0019f834(FUN_002915fc(DAT_003f3b20, &pick1, self->stage, 0)));
        self->slots[1].chara.b64 = pick1;
        self->slots[2].chara = S_00212e50(*FUN_0019f834(FUN_002915fc(DAT_003f3b20, &pick2, self->stage, 1)));
        self->slots[2].chara.b64 = pick2;
        if (DAT_003eaaf6) {
            {
                CharaRec *rival = FUN_0019fc84(0);
                HST_ASSERT(rival, "pRivalChara", 584);
                char name[256];
                FUN_000143b0(name, "Npc_998_%02d", pick1);
                FUN_002918a8("Aite1=%s\n", name);
                DAT_003eb048.set = 998;
                DAT_003eb048.number = pick1;
                FUN_000149a8(DAT_003eb048.rival1, name);
                CharaRec *copy = FUN_0019fb74(name);
                HST_ASSERT(copy, "pToCopy", 591);
                *copy = *rival;
                FUN_000149a8(copy->name, name);
                self->slots[1].chara = S_00212e50(*(S_00099c98 *)copy);
                self->slots[1].chara.s7d[3] = pick1;
                self->slots[1].chara.b64 = pick1;
            }
            {
                CharaRec *rival = FUN_0019fc84(1);
                HST_ASSERT(rival, "pRivalChara", 606);
                char name[256];
                FUN_000143b0(name, "Npc_999_%02d", pick2);
                FUN_002918a8("Aite2=%s\n", name);
                DAT_003eb048.set = 999;
                DAT_003eb048.number = pick2;
                FUN_000149a8(DAT_003eb048.rival2, name);
                CharaRec *copy = FUN_0019fb74(name);
                HST_ASSERT(copy, "pToCopy", 613);
                *copy = *rival;
                FUN_000149a8(copy->name, name);
                self->slots[2].chara = S_00212e50(*(S_00099c98 *)copy);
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
    FUN_00292864(self);
}
