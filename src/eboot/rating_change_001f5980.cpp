/* HSTMATCH module=EBOOT.BIN start=0x001f5980 end=0x001f6108 symbol=FUN_001f5980 lang=c++ helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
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
extern PlayerSetup DAT_003417b8[];
extern u8 DAT_003417b9, DAT_003417ba;
extern RatingRules *DAT_0034a77c;
extern int DAT_0034a678;
extern u8 DAT_00341c7a;
extern signed char DAT_00341d7d, DAT_00341d7e;
extern const int DAT_002ee8fc, DAT_002ee900, DAT_002ee904, DAT_002ee908, DAT_002ee90c, DAT_002ee910, DAT_002ee914;
extern int DAT_002ee918, DAT_002ee91c;
extern const char DAT_002ee920[];
CharaParam *FUN_0016b21c(int);
float FUN_0024da48(RatingRules *, int, int, int);
void FUN_00054510(IntVec *, const int *, Tag);
float FUN_0024df74(RatingRules *);
float FUN_0024df84(RatingRules *);
int FUN_0024dd40(RatingRules *, float);
float FUN_0024dd8c(RatingRules *, float);
int FUN_0024de88(RatingRules *, int, int);
void FUN_001fb824(RatingChange *, int, int);
static void FUN_001ef3f8(...) {}
}

static inline void Push(IntVec &v, const int &x, Tag)
{
    if (v.size < v.cap) {
        ++v.size;
        v.at(v.size - 1) = x;
    } else {
        FUN_00054510(&v, &x, Tag());
    }
}

static inline float Clamp(float value, const int &lo, const float &hi)
{
    return value < lo ? lo : (!(value > hi) ? value : hi);
}

static inline bool IsChara(int slot, int chara)
{
    int own = DAT_003417b8[slot].chara;
    return own == chara;
}

/* Notes an item that a level unlocks. */
static inline void Unlock(RatingChange *out, int item, int level)
{
    FUN_001ef3f8(DAT_002ee920, item);
    FUN_001fb824(out, item, level);
}

/* Works out how the match changes the rating of a player's character: the base amounts, the bonuses with their messages,
   the levels before and after, and the items the new levels unlock. */
extern "C" void FUN_001f5980(Prize *self, RatingChange *out, int slot, int top, int second, int chara, RatingChange *first)
{
    short &id = DAT_003417b8[slot].chara;
    CharaParam *param = FUN_0016b21c(id);
    float limit = DAT_0034a77c->limit;
    if (param->rating >= limit)
        out->full = 1;
    else
        out->full = 0;
    out->bonus = 0;
    out->reasons.shrink(out->reasons.size, Tag());
    out->unk34 = 0;
    out->unk38 = 0;
    float low;
    float high = FUN_0024da48(DAT_0034a77c, DAT_003417b9, DAT_003417ba, self->kind);
    if (self->kind == KIND_FINAL) {
        low = FUN_0024da48(DAT_0034a77c, DAT_003417b9, DAT_003417ba, KIND_NORMAL);
        out->bonus = 1;
        Push(out->reasons, DAT_002ee8fc, Tag());
    } else {
        low = high;
    }
    if (DAT_0034a678 == MODE_CAREER) {
        if (self->won != 0 && DAT_00341c7a == 2) {
            out->bonus = 1;
            Push(out->reasons, DAT_002ee900, Tag());
            high *= FUN_0024df74(DAT_0034a77c);
        }
        if (second == 0 && DAT_00341d7d != -1 && IsChara(slot, DAT_00341d7d)) {
            out->bonus = 1;
            Push(out->reasons, DAT_002ee904, Tag());
            high *= FUN_0024df84(DAT_0034a77c);
        } else if (second != 0 && DAT_00341d7e != -1 && IsChara(slot, DAT_00341d7e)) {
            out->bonus = 1;
            Push(out->reasons, DAT_002ee908, Tag());
            high *= FUN_0024df84(DAT_0034a77c);
        }
    }
    if (top != 0) {
        low = 100.0f;
        high = low;
        out->bonus = 1;
        Push(out->reasons, DAT_002ee90c, Tag());
        high *= FUN_0024df74(DAT_0034a77c);
        Push(out->reasons, DAT_002ee910, Tag());
        high *= FUN_0024df84(DAT_0034a77c);
        Push(out->reasons, DAT_002ee914, Tag());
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
    out->low = Clamp(out->low, DAT_002ee918, limit);
    out->high = Clamp(out->high, DAT_002ee91c, limit);
    out->from = out->now;
    out->to = out->high;
    if (out->low >= limit)
        out->bonus = 0;
    int level = FUN_0024dd40(DAT_0034a77c, out->now);
    int rest = (int)FUN_0024dd8c(DAT_0034a77c, out->now);
    if (level != LEVEL_TOP && (float)rest >= 1.0f)
        out->now += 1.0f;
    out->shown = out->now;
    out->level = FUN_0024dd40(DAT_0034a77c, out->now);
    out->lowLevel = FUN_0024dd40(DAT_0034a77c, out->low);
    out->highLevel = FUN_0024dd40(DAT_0034a77c, out->high);
    u8 known[ITEM_KINDS] = { 0 };
    for (int i = 0; i < ITEM_KINDS; i++) {
        if (FUN_0024de88(DAT_0034a77c, i, out->level))
            known[i] = 1;
    }
    for (int lv = out->level + 1; lv <= out->highLevel; lv++) {
        for (int i = 0; i < ITEM_KINDS; i++) {
            if (known[i] == 0 && FUN_0024de88(DAT_0034a77c, i, lv)) {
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
