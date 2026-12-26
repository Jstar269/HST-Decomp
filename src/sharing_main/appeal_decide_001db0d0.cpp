/* HSTMATCH module=hstp_trans_main.prx start=0x001db0d0 end=0x001db6a8 symbol=FUN_001db0d0 lang=c++ helpers=FUN_001d0468__Fe@0x001d0468-0x001d0494 */
/* Reconstruction by an AI agent: port of appeal_decide_001cc99c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Decides whether a lobby character makes an appeal to the player: every so many talks, for ordinary characters with
   room to stand in, by chance. Then draws the character the appeal is about from a table weighted by how often each
   one was met and by its level. */
#pragma inline_depth(8)
#define VEC4_MEMBERWISE_COPY
#define HST_SHARING_MAIN
#define HST_SHARING_MAIN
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
extern const char DAT_00391f58[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00391fac[];   /* source file name */
extern const char DAT_00391f84[];   /* "0 <= charaID && charaID < eMT_CHARA_NUM" */
extern int DAT_00391f4c;            /* talks per appeal */
extern int DAT_00391f50;            /* chance in percent */
extern int DAT_00391f54;            /* fewest talks per appeal */
extern float DAT_003929a0;          /* 1.0 */
extern float DAT_003929a4;          /* 200.0 */
extern const char DAT_00392834[];   /* "%d " */
extern const char DAT_003929a8[];   /* "No Appeal, event or chara bind\n" */
extern const char DAT_003929c8[];   /* "No Appeal, boss or iromono\n" */
extern const char DAT_003929e4[];   /* "No Appeal, safe position nothing\n" */
extern const char DAT_00392a08[];   /* "No Appeal, fail random %d <= %d\n" */
extern const char DAT_00392a2c[];   /* "No Appeal, appeal count %d(!= %d * N)\n" */
extern const char DAT_00392a54[];   /* "Appeal! -> calc\n  table[" */
extern const char DAT_00392a70[];   /* "]\n" */
extern const char DAT_00392a74[];   /* "  PC No. => %d\n" */
extern const char DAT_00392a84[];   /* "  PC target not found\n" */
extern SaveData *DAT_003ea8e8;
extern char DAT_003eaad8[];
extern unsigned DAT_003f3444;
extern Avatar *DAT_003f3450;
extern int DAT_003f3aac;
void FUN_00048bfc(Vec4 *out, const Vec4 *v);
ModelView *FUN_0009573c(Avatar *avatar);
RivalRecord *FUN_0019f928(const char *name);
void FUN_001c28a4(void *sound, float seconds);
bool FUN_001d8be0(TalkManager *self, const Vec4 *direction, const Vec4 *position);
int *FUN_001dcadc(int *first, int *last, Heavier compare);
void FUN_0023ba9c(int count);
int FUN_0023bab4(void);
int FUN_0023bacc(int character);
void FUN_0023bb30(int enable);
void FUN_0023bba8(int enable, unsigned seed);
bool FUN_0023bc10(void);
unsigned FUN_0023bc30(void);
bool FUN_0023c7b0(int character);
int FUN_0025df78(int table, float value);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001d0468(DAT_00391f58, text, DAT_00391fac, line); for (;;) {} } } while (0)

/* Debug log: empty in this build, but defined in the same file, so the callers keep their registers. */
static void FUN_001d0468(...)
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
    FUN_00048bfc(&r, &delta);
    return r;
}

static inline Vec4 AvatarDirection(Avatar *avatar)
{
    return FUN_0009573c(avatar)->direction;
}

static inline unsigned Rand()
{
    DAT_003f3444 = DAT_003f3444 * 0x343fd + 0x269ec3;
    return (DAT_003f3444 >> 16) & 0x7fff;
}

extern "C" void FUN_001db0d0(TalkManager *self, bool a, bool event, int c, bool bound)
{
    self->talking = true;
    self->event = event;
    self->unk0fb = a;
    self->unk100 = c;
    self->bound = bound;
    int talks = FUN_0023bab4();
    if (talks % Max(DAT_00391f4c, DAT_00391f54) == 0)
        FUN_0023ba9c(0);
    bool ok = !(self->event || self->bound);
    if (!ok)
        FUN_001d0468(DAT_003929a8);
    RivalRecord *rival = FUN_0019f928(self->rival);
    if (ok) {
        if (rival != 0) {
            ok &= rival->rank < ORDINARY_RANK;
            ok &= rival->recolor <= 0;
        } else {
            ok = false;
        }
    }
    if (!ok)
        FUN_001d0468(DAT_003929c8);
    Vec4 playerPos(*DAT_003f3450->GetPos());
    if (ok) {
        Vec4 direction;
        if (self->speaker)
            direction = FlatDelta(*self->speaker->GetPos(), playerPos);
        else
            direction = FUN_0009573c(DAT_003f3450)->direction;
        if (!FUN_001d8be0(self, &direction, &playerPos)) {
            ok = false;
            FUN_001d0468(DAT_003929e4);
        }
    }
    if (FUN_0023bc10())
        DAT_003f3444 = FUN_0023bc30();
    else
        FUN_0023bba8(1, DAT_003f3444);
    if (ok) {
        FUN_0023bb30(1);
        int count = FUN_0023bab4();
        int period = Max(DAT_00391f4c, DAT_00391f54);
        if (count % period == period - 1) {
            int percent = (int)(100.0f * (Rand() * (1.0f / 32768.0f)));
            ok = percent <= DAT_00391f50;
            if (!ok)
                FUN_001d0468(DAT_00392a08, percent, DAT_00391f50);
        } else {
            FUN_001d0468(DAT_00392a2c, FUN_0023bab4(), DAT_00391f4c);
            ok = false;
        }
    }
    if (ok) {
        FUN_001c28a4(DAT_003eaad8, 0.1f);
        int own = DAT_003f3450->body->character;
        FUN_001d0468(DAT_00392a54);
        int table[CHARACTERS];
        for (int i = 0; i < CHARACTERS; i++) {
            if (i == own) {
                table[i] = 0;
            } else if (FUN_0023c7b0(i)) {
                table[i] = FUN_0023bacc(i);
                HST_ASSERT(i >= 0 && i < CHARACTERS, DAT_00391f84, 542);
                float level = FUN_0025df78(DAT_003f3aac, DAT_003ea8e8->characters[i].level);
                table[i] = (int)Clamp((LEVEL_SPAN - level) / LEVEL_SPAN * table[i], DAT_003929a0, DAT_003929a4);
            } else {
                table[i] = 0;
            }
            FUN_001d0468(DAT_00392834, table[i]);
        }
        FUN_001d0468(DAT_00392a70);
        int *chosen = FUN_001dcadc(table, table + CHARACTERS, Heavier());
        if (chosen != table + CHARACTERS) {
            self->appealCharacter = chosen - table;
            FUN_001d0468(DAT_00392a74, self->appealCharacter);
            self->playerPos = playerPos;
            self->speakerPos = self->speaker ? *self->speaker->GetPos() : *DAT_003f3450->GetPos();
            self->appealing = true;
            self->state->appeal = true;
        } else {
            FUN_001d0468(DAT_00392a84);
        }
    }
}
