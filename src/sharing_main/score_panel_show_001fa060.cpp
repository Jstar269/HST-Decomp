/* HSTMATCH module=hstp_trans_main.prx start=0x001fa060 end=0x001fa4c0 symbol=FUN_001fa060 lang=c++ */
/* Reconstruction by an AI agent: port of score_panel_show_001ebd54.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/score_panel.h"

#pragma inline_depth(8)

extern "C" {
extern const char DAT_00394478[];       /* "" */
extern ScoreSpriteDef DAT_003961b4[];
extern ScoreRules *DAT_003e1e84;
extern unsigned char DAT_003eaaf3;
void FUN_000224c0(ScoreVec4 *out, const ScoreVec4 *v, float s);
int FUN_000dfc74(ScoreRules *, int mark);
int FUN_000e3144(ScoreRules *);
void FUN_00105470(ScoreSprite *, bool);
void FUN_00108dac(ScorePanel *);
void FUN_00113a50(ScoreText *);
const char *FUN_0020d484(int mark);
}

static inline bool Eq(int a, int b) { return a == b; }

static inline ScoreVec4 Scale(const ScoreVec4 &v, float s)
{
    ScoreVec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline int Tile(int i) { return DAT_003961b4[i].tile; }
static inline void SetTile(ScorePanel *self, int i, int n)
{
    self->sprite[i]->SetTile(DAT_003961b4[i].Tile(n));
}

static inline void SetText(ScoreText *text, const char *s, int align)
{
    text->text = s;
    text->align = align;
    FUN_00113a50(text);
}

/* Same body as FUN_0011fa74. */
static inline void SetShadow(ScoreText *text, unsigned c)
{
    text->shadow = c;
    ScoreVec4 v;
    v.x = (float)(c & 0xff);
    v.y = (float)((c >> 8) & 0xff);
    v.z = (float)((c >> 16) & 0xff);
    v.w = (float)((c >> 24) & 0xff);
    text->shadowColor = Scale(v, 0.008f);
}

/* Shows the panel for the current score: the numbers of sets and games, each side's points, the point that is being
   played for, and the marks of the rules in force. */
extern "C" void FUN_001fa060(ScorePanel *self)
{
    const int *points = self->points;
    self->cursor->Show(1);
    int games = DAT_003e1e84->games;
    int sets = DAT_003e1e84->sets;
    int doubles = DAT_003eaaf3 ? 1 : 0;
    SetTile(self, 1, games);
    self->sprite[1]->color = 0x802a237f;
    SetTile(self, 2, sets);
    self->sprite[2]->color = 0x80004b7f;
    SetTile(self, 4, doubles);
    SetTile(self, 5, self->count);
    FUN_00105470(self->sprite[22], self->count != 0);
    FUN_00105470(self->sprite[23], Eq(self->count, 0));
    for (int i = 0; i < SCORE_SIDES; i++) {
        if (self->tieBreak) {
            FUN_00105470(self->sprite[15 + i], 1);
            FUN_00105470(self->sprite[12], 1);
            int cell = 13 + i;
            FUN_00105470(self->sprite[cell], 0);
            self->sprite[cell]->SetTile(DAT_003961b4[cell].tile + points[i]);
        } else {
            FUN_00105470(self->sprite[12], 1);
            FUN_00105470(self->sprite[13 + i], 1);
            int cell = 15 + i;
            FUN_00105470(self->sprite[cell], 0);
            self->sprite[cell]->SetTile(DAT_003961b4[cell].tile + points[i]);
        }
        unsigned cell = 17 + i;
        FUN_00105470(self->sprite[cell], 1);
    }
    FUN_00105470(self->sprite[11], 0);
    if (self->matchPoint)
        SetTile(self, 11, 2);
    else if (self->setPoint)
        SetTile(self, 11, 1);
    else if (self->gamePoint)
        SetTile(self, 11, 0);
    else if (self->tieBreak)
        SetTile(self, 11, 3);
    else
        FUN_00105470(self->sprite[11], 1);
    if ((unsigned char)FUN_000e3144(DAT_003e1e84)) {
        FUN_00105470(self->sprite[19], 1);
        for (int i = 0; i < SCORE_SIDES; i++) {
            FUN_00105470(self->sprite[15 + i], 1);
            FUN_00105470(self->sprite[13 + i], 1);
        }
    }
    int n = 0;
    for (int mark = 1; mark < SCORE_MARKS; mark++) {
        if (FUN_000dfc74(DAT_003e1e84, mark)) {
            FUN_00105470(self->sprite[9 + n], 0);
            FUN_00105470(self->sprite[7 + n], 0);
            SetText(self->mark[n], FUN_0020d484(mark), 1);
            SetShadow(self->mark[n], 0x80000000);
            n++;
            if (n >= SCORE_SIDES)
                break;
        }
    }
    /* Clears the mark after the last used one, every time (retail). */
    for (int i = n; i < SCORE_SIDES; i++) {
        FUN_00105470(self->sprite[9 + n], 1);
        FUN_00105470(self->sprite[7 + n], 1);
        SetText(self->mark[n], DAT_00394478, 0);
    }
    FUN_00108dac(self);
}
