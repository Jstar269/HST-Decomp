/* HSTMATCH module=EBOOT.BIN start=0x001eb000 end=0x001eb4a0 symbol=FUN_001eb000 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (wip/FUN_001eb000_near.cpp gave the call order); corrected by an AI agent (Claude Code, claude-opus-5-6): the marks are cleared directly instead of through a method; the pragma is a setting of the original project; exact match verified; names and types await human review. */
#include "hst/char_param.h"
#include "hst/rival_chara.h"

#pragma opt_unroll_loops off

enum { CARD_PLAYERS = 4, CARD_MARKS = 4, NO_MARK = 255 };

/* Character state: the table record and what the match adds to it. */
struct CharaState : public CharaRec {
    FlagPair p9c;
    unsigned char b9e, b9f;
    char strength;                      /* 0xa0 */
    Float4 va4;
    float fb4;
    int ib8;
    short arr_bc[6];
    CharaState();                       /* 0xd7d80 */
    ~CharaState();                      /* 0xd7e30 */
};
struct PlayerSlot {
    char pad00[0x18];
    CharaState chara;                   /* 0x18 */
    char pade0[0x40];
};

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));

struct Sprite {
    char pad00[0x24];
    int tile;                           /* 0x24 */
    int shownTile;                      /* 0x28 */
};
struct Text {
    char pad00[0xf8];
    const char *text;                   /* 0x0f8 */
    char padfc[0x118 - 0xfc];
    unsigned shadow;                    /* 0x118 */
    Vec4 shadowColor;                   /* 0x120 */
    char pad130[8];
    int align;                          /* 0x138 */
};
struct SpriteDef { int group; const char *name; int tile; };
struct CardOrder { int sprite[6]; };
struct ParamSet { CharParamTable table; char pad08[16]; };

struct PlayerCards {
    char pad000[0x70];
    Sprite *sprite[(0x29c - 0x70) / 4]; /* 0x070 */
    Text *mark[CARD_PLAYERS][CARD_MARKS]; /* 0x29c */
    char pad2dc[0x32c - 0x2dc];
    int id[CARD_PLAYERS];               /* 0x32c */
    const char *name[CARD_PLAYERS];     /* 0x33c */
    bool special[CARD_PLAYERS];         /* 0x34c */
    int stat0[CARD_PLAYERS];            /* 0x350 */
    int stat1[CARD_PLAYERS];            /* 0x360 */
    int stat2[CARD_PLAYERS];            /* 0x370 */
    int stat3[CARD_PLAYERS];            /* 0x380 */
    int stat4[CARD_PLAYERS];            /* 0x390 */
    int marks[CARD_PLAYERS][CARD_MARKS]; /* 0x3a0 */
};

extern "C" {
extern PlayerSlot DAT_003417b8[];
extern ParamSet *DAT_00341508;
extern CardOrder DAT_002ee0f8;
extern SpriteDef DAT_002eda10[];
extern const char DAT_002ec54c[];       /* "" */
void FUN_002045e8(CharaState *, short, short, short, short, short, short, unsigned char, char);
unsigned FUN_00165004(CharParamTable *, const char *);
int FUN_00164c60(CharParam *, CharaState *);
int FUN_00164d00(CharParam *, CharaState *);
int FUN_00164e24(CharParam *, CharaState *);
int FUN_00164f64(CharParam *, CharaState *);
int FUN_00164ec4(CharParam *, CharaState *);
void FUN_002182a0(int *marks, int id, bool special, const char *name);
const char *FUN_001fea10(int, int, int);
void FUN_000ffb3c(Sprite *, int);
void FUN_0010d4a8(Text *);
void FUN_00022498(Vec4 *out, const Vec4 *v, float s);
}

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
    return r;
}
static inline void SetShadow(Text *text, unsigned c)
{
    text->shadow = c;
    Vec4 v;
    v.x = (float)(c & 0xff);
    v.y = (float)((c >> 8) & 0xff);
    v.z = (float)((c >> 16) & 0xff);
    v.w = (float)((c >> 24) & 0xff);
    text->shadowColor = Scale(v, 0.008f);
}
static inline void SetText(Text *text, const char *s, int align)
{
    text->text = s;
    text->align = align;
    FUN_0010d4a8(text);
}
static inline void SetTile(Sprite *s, int t) { s->tile = t; s->shownTile = t; }
static inline bool IsSecondHalf(int mark) { return mark >= 13; }

/* Fills one player's card: the character's record, the five values taken from the parameter table and the four marks. */
extern "C" void FUN_001eb000(PlayerCards *self, int i, bool doubles)
{
    CharaState &chara = DAT_003417b8[i].chara;
    if (chara.a00[0] >= 15)
        self->special[i] = true;
    else
        self->special[i] = false;
    if (self->special[i])
        self->id[i] = chara.h20;
    else
        self->id[i] = chara.a00[0];
    self->name[i] = chara.s68;
    unsigned row = FUN_00165004(&DAT_00341508[self->special[i]].table, self->name[i]);
    CharParam *param = &DAT_00341508[self->special[i]].table.entries[row];
    CharaState state;
    FUN_002045e8(&state, chara.a00[0], chara.a00[1], chara.a00[2], chara.a00[3], chara.a00[4], chara.a00[5], chara.b67, chara.strength);
    self->stat0[i] = FUN_00164c60(param, &state);
    self->stat1[i] = FUN_00164d00(param, &state);
    self->stat2[i] = FUN_00164e24(param, &state);
    self->stat3[i] = FUN_00164f64(param, &state);
    self->stat4[i] = FUN_00164ec4(param, &state);
    for (unsigned j = 0; j < CARD_MARKS; ++j)
        self->marks[i][j] = 0;
    FUN_002182a0(self->marks[i], self->id[i], self->special[i], chara.s68);
    CardOrder order = DAT_002ee0f8;
    int card = i + (doubles ? 2 : 0);
    int first = order.sprite[card];
    SetTile(self->sprite[first], self->stat0[i] + DAT_002eda10[first].tile);
    SetTile(self->sprite[first + 1], self->stat1[i] + DAT_002eda10[first + 1].tile);
    SetTile(self->sprite[first + 2], self->stat2[i] + DAT_002eda10[first + 2].tile);
    SetTile(self->sprite[first + 3], self->stat3[i] + DAT_002eda10[first + 3].tile);
    SetTile(self->sprite[first + 4], self->stat4[i] + DAT_002eda10[first + 4].tile);
    for (unsigned j = 0; j < CARD_MARKS; j++) {
        if (self->marks[i][j] != NO_MARK) {
            FUN_000ffb3c(self->sprite[first + j + 10], 0);
            SetTile(self->sprite[first + j + 10], DAT_002eda10[first + j + 10].tile + IsSecondHalf(self->marks[i][j]));
            int mark = self->marks[i][j];
            if (mark >= 14)
                mark -= 14;
            SetText(self->mark[card][j], FUN_001fea10(11, 3, mark), 1);
            SetShadow(self->mark[card][j], 0x80000000);
        } else {
            FUN_000ffb3c(self->sprite[first + j + 10], 1);
            SetText(self->mark[card][j], DAT_002ec54c, 0);
        }
    }
}
