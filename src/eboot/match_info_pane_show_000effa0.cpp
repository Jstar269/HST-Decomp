/* HSTMATCH module=EBOOT.BIN start=0x000effa0 end=0x000f031c symbol=FUN_000effa0 lang=c++ data=0x002d73c0 */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Fills the pane that tells the match before a set starts: the number of the set, the format of the match and the names
   of up to two special rules. */
#include "hst/rule_obj.h"

#define RULE_KIND_COUNT 21          /* special rules, counted from 1 */
#define SHOWN_RULE_COUNT 2
#define NO_RULE (-1)
#define COLOR_SETS 0x802a237f
#define COLOR_GAMES 0x80004b7f

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

/* Picture whose shown cell depends on a number. */
struct PaneQuad {
    unsigned color;                 /* 0x00 */
    char pad04[0x24 - 4];
    int cell;                       /* 0x24 */
    int baseCell;                   /* 0x28 */
    void SetCell(int n) { cell = n; baseCell = n; }
};

struct PaneText {
    char pad00[0xf8];
    const char *text;               /* 0xf8 */
    char padfc[0x118 - 0xfc];
    unsigned color;                 /* 0x118 */
    Vec4 colorScaled;               /* 0x120 */
    char pad130[0x138 - 0x130];
    int unk138;                     /* 0x138 */
};

struct PaneLayer {
    virtual void Unk0();
    virtual void Hide(bool hide);
};

enum {
    kQuadSet, kQuadUnk1, kQuadUnk2, kQuadRule, kQuadRule2, kQuadSets, kQuadGames, kQuadDeuce, kQuadCount
};

struct MatchInfoPane {
    char pad00[0x58];
    PaneLayer *layer[3];            /* 0x58 */
    PaneQuad *quad[kQuadCount];     /* 0x64 */
    PaneText *ruleName[SHOWN_RULE_COUNT];   /* 0x84 */
    int frame;                      /* 0x8c */
    int set;                        /* 0x90 */
    float scale;                    /* 0x94 */
};

struct QuadDef {
    int layer;
    int name;
    int cell;                       /* first cell of the picture, filled in when the pane is built */
};

struct RuleSetup {
    char pad00[3];
    unsigned char deuce;            /* 0x03 */
};

extern "C" {
extern RuleObj *DAT_00338b44;
extern RuleSetup DAT_003417b8;
extern QuadDef DAT_002d7318[kQuadCount];
extern const char DAT_002d73c8[];   /* "" */
void FUN_000f0350(MatchInfoPane *);
void FUN_001036f8(MatchInfoPane *, int hide);
int FUN_000dbc54(RuleObj *, int kind);
void FUN_000ffb3c(PaneQuad *, int hide);
const char *FUN_001fecb4(int kind);
void FUN_0010d4a8(PaneText *);
void FUN_00022498(float scale, Vec4 *out, const Vec4 *in);
}

static inline Vec4 Scale(float s, const Vec4 &v) { Vec4 r; FUN_00022498(s, &r, &v); return r; }

static inline void SetText(PaneText *item, const char *text, int unk)
{
    item->text = text;
    item->unk138 = unk;
    FUN_0010d4a8(item);
}

static inline void SetColor(PaneText *item, int r, int g, int b, int a)
{
    item->color = a << 24 | b << 16 | g << 8 | r;
    Vec4 v;
    v.x = r;
    v.y = g;
    v.z = b;
    v.w = a;
    item->colorScaled = Scale(0.008f, v);
}

extern "C" void FUN_000effa0(MatchInfoPane *self)
{
    FUN_000f0350(self);
    self->frame = 0;
    FUN_001036f8(self, 0);

    int set = DAT_00338b44->sets[0] + DAT_00338b44->sets[1];
    int rules[SHOWN_RULE_COUNT] = { NO_RULE, NO_RULE };
    int sets = DAT_00338b44->numSets - 1;
    int games = DAT_00338b44->gamesPerSet - 1;
    int deuce = DAT_003417b8.deuce != 0;
    self->quad[kQuadSet]->SetCell(DAT_002d7318[kQuadSet].cell + set);
    self->set = set;
    self->layer[0]->Hide(set == 0);

    int count = 0;
    for (int kind = 1; kind < RULE_KIND_COUNT; kind++) {
        if (FUN_000dbc54(DAT_00338b44, kind)) {
            rules[count++] = kind;
            if (count >= SHOWN_RULE_COUNT)
                break;
        }
    }
    for (int i = count; i < SHOWN_RULE_COUNT; i++)
        rules[i] = NO_RULE;

    for (int i = 0; i < SHOWN_RULE_COUNT; i++) {
        if (rules[i] >= 0) {
            FUN_000ffb3c(self->quad[kQuadRule + i], 0);
            SetText(self->ruleName[i], FUN_001fecb4(rules[i]), 1);
            SetColor(self->ruleName[i], 0, 0, 0, 128);
        } else {
            FUN_000ffb3c(self->quad[kQuadRule + i], 1);
            SetText(self->ruleName[i], DAT_002d73c8, 0);
        }
    }

    self->quad[kQuadSets]->SetCell(DAT_002d7318[kQuadSets].cell + sets);
    self->quad[kQuadSets]->color = COLOR_SETS;
    self->quad[kQuadGames]->SetCell(DAT_002d7318[kQuadGames].cell + games);
    self->quad[kQuadGames]->color = COLOR_GAMES;
    self->quad[kQuadDeuce]->SetCell(DAT_002d7318[kQuadDeuce].cell + deuce);
}
