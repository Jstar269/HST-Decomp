/* HSTMATCH module=EBOOT.BIN start=0x001cc99c end=0x001ccf40 symbol=FUN_001cc99c lang=c++ helpers=FUN_001c5018__Fe@0x001c5018-0x001c5044 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Decides whether a lobby character makes an appeal to the player: every so many talks, for ordinary characters with
   room to stand in, by chance. Then draws the character the appeal is about from a table weighted by how often each
   one was met and by its level. */
#pragma inline_depth(8)
#define VEC4_MEMBERWISE_COPY
#include "hst/vec4_math.h"

enum { CHARACTERS = 15, ORDINARY_RANK = 2 };
#define LEVEL_SPAN 9.0f

struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const Vec4 *GetPos();
};

struct PlayerBody {
    char pad000[0x1b4];
    int character;          /* 0x1b4 */
};

struct Avatar {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual const Vec4 *GetPos();
    char pad04[0x50 - 4];
    PlayerBody *body;       /* 0x50 */
};

struct ModelView {
    Vec4 r0, r1;
    Vec4 direction;         /* 0x20 */
};

struct RivalRecord {
    char pad00[0x26];
    unsigned char rank;     /* 0x26 */
    char pad27[0x2c - 0x27];
    signed char recolor;    /* 0x2c */
};

struct CharacterStats {
    float level;            /* 0x00 */
    char pad04[0x38 - 4];
};

struct SaveData {
    char pad00[0x88];
    CharacterStats characters[CHARACTERS]; /* 0x88 */
};

struct TalkState {
    char pad00[0x65];
    unsigned char appeal;   /* 0x65 */
};

struct TalkManager {
    char pad000[0x94];
    Actor *speaker;         /* 0x094 */
    char pad098[0xa0 - 0x98];
    Vec4 playerPos;         /* 0x0a0 */
    Vec4 speakerPos;        /* 0x0b0 */
    int appealCharacter;    /* 0x0c0 */
    char pad0c4[0xf9 - 0xc4];
    bool talking;           /* 0x0f9 */
    bool event;             /* 0x0fa */
    bool unk0fb;            /* 0x0fb */
    char pad0fc;
    bool bound;             /* 0x0fd */
    bool appealing;         /* 0x0fe */
    char pad0ff;
    int unk100;             /* 0x100 */
    char rival[0x15c - 0x104]; /* 0x104 */
    TalkState *state;       /* 0x15c */
};

struct Heavier {
};

extern "C" {
extern int DAT_002ea2f4;            /* talks per appeal */
extern int DAT_002ea2f8;            /* chance in percent */
extern int DAT_002ea2fc;            /* fewest talks per appeal */
extern float DAT_002eab8c;          /* 1.0 */
extern float DAT_002eab90;          /* 200.0 */
extern const char DAT_002eaa64[];   /* "%d " */
extern const char DAT_002eab94[];   /* "No Appeal, event or chara bind\n" */
extern const char DAT_002eabb4[];   /* "No Appeal, boss or iromono\n" */
extern const char DAT_002eabd0[];   /* "No Appeal, safe position nothing\n" */
extern const char DAT_002eabf4[];   /* "No Appeal, fail random %d <= %d\n" */
extern const char DAT_002eac18[];   /* "No Appeal, appeal count %d(!= %d * N)\n" */
extern const char DAT_002eac40[];   /* "Appeal! -> calc\n  table[" */
extern const char DAT_002eac5c[];   /* "]\n" */
extern const char DAT_002eac60[];   /* "  PC No. => %d\n" */
extern const char DAT_002eac70[];   /* "  PC target not found\n" */
extern SaveData *DAT_003415a8;
extern char DAT_0034179c[];
extern unsigned DAT_0034a10c;
extern Avatar *DAT_0034a118;
extern int DAT_0034a77c;
void FUN_00048f08(Vec4 *out, const Vec4 *v);
ModelView *FUN_00093818(Avatar *avatar);
RivalRecord *FUN_00193118(const char *name);
void FUN_001b4848(void *sound, float seconds);
bool FUN_001ca60c(TalkManager *self, const Vec4 *direction, const Vec4 *position);
int *FUN_001ce400(int *first, int *last, Heavier compare);
void FUN_0022c02c(int count);
int FUN_0022c044(void);
int FUN_0022c05c(int character);
void FUN_0022c07c(int enable);
void FUN_0022c0f4(int enable, unsigned seed);
bool FUN_0022c15c(void);
unsigned FUN_0022c17c(void);
bool FUN_0022ca58(int character);
int FUN_0024dd40(int table, float value);
}

/* Debug log: empty in this build, but defined in the same file, so the callers keep their registers. */
static void FUN_001c5018(...)
{
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

static inline float Clamp(float value, const float &low, const float &high)
{
    return value < low ? low : value > high ? high : value;
}

static inline Vec4 FlatDelta(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4 delta = a - b;
    FUN_00048f08(&r, &delta);
    return r;
}

static inline Vec4 AvatarDirection(Avatar *avatar)
{
    return FUN_00093818(avatar)->direction;
}

static inline unsigned Rand()
{
    DAT_0034a10c = DAT_0034a10c * 0x343fd + 0x269ec3;
    return (DAT_0034a10c >> 16) & 0x7fff;
}

extern "C" void FUN_001cc99c(TalkManager *self, bool a, bool event, int c, bool bound)
{
    self->talking = true;
    self->event = event;
    self->unk0fb = a;
    self->unk100 = c;
    self->bound = bound;
    int talks = FUN_0022c044();
    if (talks % Max(DAT_002ea2f4, DAT_002ea2fc) == 0)
        FUN_0022c02c(0);
    bool ok = !(self->event || self->bound);
    if (!ok)
        FUN_001c5018(DAT_002eab94);
    RivalRecord *rival = FUN_00193118(self->rival);
    if (ok) {
        if (rival != 0) {
            ok &= rival->rank < ORDINARY_RANK;
            ok &= rival->recolor <= 0;
        } else {
            ok = false;
        }
    }
    if (!ok)
        FUN_001c5018(DAT_002eabb4);
    Vec4 playerPos(*DAT_0034a118->GetPos());
    if (ok) {
        Vec4 direction;
        if (self->speaker)
            direction = FlatDelta(*self->speaker->GetPos(), playerPos);
        else
            direction = FUN_00093818(DAT_0034a118)->direction;
        if (!FUN_001ca60c(self, &direction, &playerPos)) {
            ok = false;
            FUN_001c5018(DAT_002eabd0);
        }
    }
    if (FUN_0022c15c())
        DAT_0034a10c = FUN_0022c17c();
    else
        FUN_0022c0f4(1, DAT_0034a10c);
    if (ok) {
        FUN_0022c07c(1);
        int count = FUN_0022c044();
        int period = Max(DAT_002ea2f4, DAT_002ea2fc);
        if (count % period == period - 1) {
            int percent = (int)(100.0f * (Rand() * (1.0f / 32768.0f)));
            ok = percent <= DAT_002ea2f8;
            if (!ok)
                FUN_001c5018(DAT_002eabf4, percent, DAT_002ea2f8);
        } else {
            FUN_001c5018(DAT_002eac18, FUN_0022c044(), DAT_002ea2f4);
            ok = false;
        }
    }
    if (ok) {
        FUN_001b4848(DAT_0034179c, 0.1f);
        int own = DAT_0034a118->body->character;
        FUN_001c5018(DAT_002eac40);
        int table[CHARACTERS];
        for (int i = 0; i < CHARACTERS; i++) {
            if (i == own) {
                table[i] = 0;
            } else if (FUN_0022ca58(i)) {
                table[i] = FUN_0022c05c(i);
                float level = FUN_0024dd40(DAT_0034a77c, DAT_003415a8->characters[i].level);
                table[i] = (int)Clamp((LEVEL_SPAN - level) / LEVEL_SPAN * table[i], DAT_002eab8c, DAT_002eab90);
            } else {
                table[i] = 0;
            }
            FUN_001c5018(DAT_002eaa64, table[i]);
        }
        FUN_001c5018(DAT_002eac5c);
        int *chosen = FUN_001ce400(table, table + CHARACTERS, Heavier());
        if (chosen != table + CHARACTERS) {
            self->appealCharacter = chosen - table;
            FUN_001c5018(DAT_002eac60, self->appealCharacter);
            self->playerPos = playerPos;
            self->speakerPos = self->speaker ? *self->speaker->GetPos() : *DAT_0034a118->GetPos();
            self->appealing = true;
            self->state->appeal = true;
        } else {
            FUN_001c5018(DAT_002eac70);
        }
    }
}
