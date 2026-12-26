/* HSTMATCH module=EBOOT.BIN start=0x001ebd54 end=0x001ec1b4 symbol=FUN_001ebd54 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/score_panel.h"

#pragma inline_depth(8)

extern "C" {
extern const char DAT_002ec54c[];       /* "" */
extern ScoreSpriteDef DAT_002ee288[];
extern ScoreRules *DAT_00338b44;
extern unsigned char DAT_003417bb;
void FUN_00022498(ScoreVec4 *out, const ScoreVec4 *v, float s);
int FUN_000dbc54(ScoreRules *, int mark);
int FUN_000def58(ScoreRules *);
void FUN_000ffb3c(ScoreSprite *, bool);
void FUN_00103480(ScorePanel *);
void FUN_0010d4a8(ScoreText *);
const char *FUN_001fecb4(int mark);
}

static inline bool Eq(int a, int b) { return a == b; }

static inline ScoreVec4 Scale(const ScoreVec4 &v, float s)
{
    ScoreVec4 r;
    FUN_00022498(&r, &v, s);
    return r;
}

static inline int Tile(int i) { return DAT_002ee288[i].tile; }
static inline void SetTile(ScorePanel *self, int i, int n)
{
    self->sprite[i]->SetTile(DAT_002ee288[i].Tile(n));
}

static inline void SetText(ScoreText *text, const char *s, int align)
{
    text->text = s;
    text->align = align;
    FUN_0010d4a8(text);
}

/* Same body as FUN_00115cac. */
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
extern "C" void FUN_001ebd54(ScorePanel *self)
{
    const int *points = self->points;
    self->cursor->Show(1);
    int games = DAT_00338b44->games;
    int sets = DAT_00338b44->sets;
    int doubles = DAT_003417bb ? 1 : 0;
    SetTile(self, 1, games);
    self->sprite[1]->color = 0x802a237f;
    SetTile(self, 2, sets);
    self->sprite[2]->color = 0x80004b7f;
    SetTile(self, 4, doubles);
    SetTile(self, 5, self->count);
    FUN_000ffb3c(self->sprite[22], self->count != 0);
    FUN_000ffb3c(self->sprite[23], Eq(self->count, 0));
    for (int i = 0; i < SCORE_SIDES; i++) {
        if (self->tieBreak) {
            FUN_000ffb3c(self->sprite[15 + i], 1);
            FUN_000ffb3c(self->sprite[12], 1);
            int cell = 13 + i;
            FUN_000ffb3c(self->sprite[cell], 0);
            self->sprite[cell]->SetTile(DAT_002ee288[cell].tile + points[i]);
        } else {
            FUN_000ffb3c(self->sprite[12], 1);
            FUN_000ffb3c(self->sprite[13 + i], 1);
            int cell = 15 + i;
            FUN_000ffb3c(self->sprite[cell], 0);
            self->sprite[cell]->SetTile(DAT_002ee288[cell].tile + points[i]);
        }
        unsigned cell = 17 + i;
        FUN_000ffb3c(self->sprite[cell], 1);
    }
    FUN_000ffb3c(self->sprite[11], 0);
    if (self->matchPoint)
        SetTile(self, 11, 2);
    else if (self->setPoint)
        SetTile(self, 11, 1);
    else if (self->gamePoint)
        SetTile(self, 11, 0);
    else if (self->tieBreak)
        SetTile(self, 11, 3);
    else
        FUN_000ffb3c(self->sprite[11], 1);
    if ((unsigned char)FUN_000def58(DAT_00338b44)) {
        FUN_000ffb3c(self->sprite[19], 1);
        for (int i = 0; i < SCORE_SIDES; i++) {
            FUN_000ffb3c(self->sprite[15 + i], 1);
            FUN_000ffb3c(self->sprite[13 + i], 1);
        }
    }
    int n = 0;
    for (int mark = 1; mark < SCORE_MARKS; mark++) {
        if (FUN_000dbc54(DAT_00338b44, mark)) {
            FUN_000ffb3c(self->sprite[9 + n], 0);
            FUN_000ffb3c(self->sprite[7 + n], 0);
            SetText(self->mark[n], FUN_001fecb4(mark), 1);
            SetShadow(self->mark[n], 0x80000000);
            n++;
            if (n >= SCORE_SIDES)
                break;
        }
    }
    /* Clears the mark after the last used one, every time (retail). */
    for (int i = n; i < SCORE_SIDES; i++) {
        FUN_000ffb3c(self->sprite[9 + n], 1);
        FUN_000ffb3c(self->sprite[7 + n], 1);
        SetText(self->mark[n], DAT_002ec54c, 0);
    }
    FUN_00103480(self);
}
