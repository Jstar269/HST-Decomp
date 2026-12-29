/* HSTMATCH module=hstp_trans_main.prx start=0x00203f80 end=0x00204708 symbol=FUN_00203f80 lang=c++ helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of rating_change_001f5980.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
#include "hst/player_setup.h"

typedef unsigned char u8;

struct Tag {};

struct IntVec {
    int *data;
    unsigned size;
    unsigned cap;
    int &at(unsigned i) { return data[i]; }
    void shrink(int n, Tag) { size -= n; }
};

/* Result of the calculation. */
struct RatingChange {
    u8 full;        /* 0x00 the rating was at its limit before */
    u8 bonus;       /* 0x01 */
    float now;      /* 0x04 */
    float low;      /* 0x08 */
    float high;     /* 0x0c */
    float from;     /* 0x10 */
    float to;       /* 0x14 */
    float shown;    /* 0x18 */
    int level;      /* 0x1c */
    int lowLevel;   /* 0x20 */
    int highLevel;  /* 0x24 */
    IntVec reasons; /* 0x28 message of each bonus */
    int unk34;      /* 0x34 */
    u8 unk38;       /* 0x38 */
};

struct CharaParam {
    char pad00[4];
    float rating;   /* 0x04 */
};

struct RatingRules {
    char pad00[0x50];
    float limit;    /* 0x50 */
};

struct Prize {
    char pad000[0x521];
    u8 won;         /* 0x521 */
    char pad522[2];
    int kind;       /* 0x524 */
};

enum { KIND_FINAL = 5, KIND_NORMAL = 3, MODE_CAREER = 42, LEVEL_TOP = 9, ITEM_KINDS = 18, ITEM_SKIP_A = 10, ITEM_SKIP_B = 17 };

extern "C" {
extern PlayerSetup DAT_003eaaf0[];
extern u8 DAT_003eaaf1, DAT_003eaaf2;
extern RatingRules *DAT_003f3aac;
extern int DAT_003f39a8;
extern u8 DAT_003eafb2;
extern signed char DAT_003eb0b5, DAT_003eb0b6;
extern const int DAT_003968fc, DAT_00396900, DAT_00396904, DAT_00396908, DAT_0039690c, DAT_00396910, DAT_00396914;
extern int DAT_00396918, DAT_0039691c;
extern const char DAT_00396920[];
CharaParam *FUN_001773e0(int);
float FUN_0025dc80(RatingRules *, int, int, int);
void FUN_0005505c(IntVec *, const int *, Tag);
float FUN_0025e1ac(RatingRules *);
float FUN_0025e1bc(RatingRules *);
int FUN_0025df78(RatingRules *, float);
float FUN_0025dfc4(RatingRules *, float);
int FUN_0025e0c0(RatingRules *, int, int);
void FUN_00209f3c(RatingChange *, int, int);
static void FUN_001fbc18(...) {}
}

static inline void Push(IntVec &v, const int &x, Tag)
{
    if (v.size < v.cap) {
        ++v.size;
        v.at(v.size - 1) = x;
    } else {
        FUN_0005505c(&v, &x, Tag());
    }
}

static inline float Clamp(float value, const int &lo, const float &hi)
{
    return value < lo ? lo : (!(value > hi) ? value : hi);
}

static inline bool IsChara(int slot, int chara)
{
    int own = DAT_003eaaf0[slot].chara;
    return own == chara;
}

/* Notes an item that a level unlocks. */
static inline void Unlock(RatingChange *out, int item, int level)
{
    FUN_001fbc18(DAT_00396920, item);
    FUN_00209f3c(out, item, level);
}

/* Works out how the match changes the rating of a player's character: the base amounts, the bonuses with their messages,
   the levels before and after, and the items the new levels unlock. */
extern "C" void FUN_00203f80(Prize *self, RatingChange *out, int slot, int top, int second, int chara, RatingChange *first)
{
    short &id = DAT_003eaaf0[slot].chara;
    CharaParam *param = FUN_001773e0(id);
    float limit = DAT_003f3aac->limit;
    if (param->rating >= limit)
        out->full = 1;
    else
        out->full = 0;
    out->bonus = 0;
    out->reasons.shrink(out->reasons.size, Tag());
    out->unk34 = 0;
    out->unk38 = 0;
    float low;
    float high = FUN_0025dc80(DAT_003f3aac, DAT_003eaaf1, DAT_003eaaf2, self->kind);
    if (self->kind == KIND_FINAL) {
        low = FUN_0025dc80(DAT_003f3aac, DAT_003eaaf1, DAT_003eaaf2, KIND_NORMAL);
        out->bonus = 1;
        Push(out->reasons, DAT_003968fc, Tag());
    } else {
        low = high;
    }
    if (DAT_003f39a8 == MODE_CAREER) {
        if (self->won != 0 && DAT_003eafb2 == 2) {
            out->bonus = 1;
            Push(out->reasons, DAT_00396900, Tag());
            high *= FUN_0025e1ac(DAT_003f3aac);
        }
        if (second == 0 && DAT_003eb0b5 != -1 && IsChara(slot, DAT_003eb0b5)) {
            out->bonus = 1;
            Push(out->reasons, DAT_00396904, Tag());
            high *= FUN_0025e1bc(DAT_003f3aac);
        } else if (second != 0 && DAT_003eb0b6 != -1 && IsChara(slot, DAT_003eb0b6)) {
            out->bonus = 1;
            Push(out->reasons, DAT_00396908, Tag());
            high *= FUN_0025e1bc(DAT_003f3aac);
        }
    }
    if (top != 0) {
        low = 100.0f;
        high = low;
        out->bonus = 1;
        Push(out->reasons, DAT_0039690c, Tag());
        high *= FUN_0025e1ac(DAT_003f3aac);
        Push(out->reasons, DAT_00396910, Tag());
        high *= FUN_0025e1bc(DAT_003f3aac);
        Push(out->reasons, DAT_00396914, Tag());
    }
    if (second != 0) {
        low *= 0.5f;
        high *= 0.5f;
    }
    if (second != 0 && id == chara) {
        out->now = first->to;
        out->low = first->to + low;
        out->high = first->to + high;
    } else {
        out->now = param->rating;
        out->low = param->rating + low;
        out->high = param->rating + high;
    }
    out->low = Clamp(out->low, DAT_00396918, limit);
    out->high = Clamp(out->high, DAT_0039691c, limit);
    out->from = out->now;
    out->to = out->high;
    if (out->low >= limit)
        out->bonus = 0;
    int level = FUN_0025df78(DAT_003f3aac, out->now);
    int rest = (int)FUN_0025dfc4(DAT_003f3aac, out->now);
    if (level != LEVEL_TOP && (float)rest >= 1.0f)
        out->now += 1.0f;
    out->shown = out->now;
    out->level = FUN_0025df78(DAT_003f3aac, out->now);
    out->lowLevel = FUN_0025df78(DAT_003f3aac, out->low);
    out->highLevel = FUN_0025df78(DAT_003f3aac, out->high);
    u8 known[ITEM_KINDS] = { 0 };
    for (int i = 0; i < ITEM_KINDS; i++) {
        if (FUN_0025e0c0(DAT_003f3aac, i, out->level))
            known[i] = 1;
    }
    for (int lv = out->level + 1; lv <= out->highLevel; lv++) {
        for (int i = 0; i < ITEM_KINDS; i++) {
            if (known[i] == 0 && FUN_0025e0c0(DAT_003f3aac, i, lv)) {
                switch (i) {
                case ITEM_SKIP_A:
                case ITEM_SKIP_B:
                    break;
                default:
                    Unlock(out, i, lv);
                    break;
                }
            }
        }
    }
}
