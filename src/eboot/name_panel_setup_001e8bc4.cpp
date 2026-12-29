/* HSTMATCH module=EBOOT.BIN start=0x001e8bc4 end=0x001e995c symbol=FUN_001e8bc4 lang=c++ */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from an earlier draft (lane big); corrected by an AI agent (Claude Code, claude-opus-5-6): the level is a plain local and SetTile adds the picture number in one expression; the types come from hst/name_panel.h and the number of digits from ScoreDigits; exact match verified; names and types await human review. */
#include "hst/name_panel.h"

struct NameView {
    char pad000[0x198];
    int side;                           /* 0x198 */
};

extern "C" {
extern ScoreSpriteDef DAT_002ec980[];
extern const ColorPair DAT_002ed2ac;
extern NameView *DAT_00338ac4;
extern NameRules *DAT_00338b44;
extern NameGame *DAT_003386b0;
extern NameSetup DAT_003417b8[NAME_COUNT];
extern int DAT_0034a678;                /* game mode */
void FUN_00022498(ScoreVec4 *out, const ScoreVec4 *v, float s);
bool FUN_000def58(NameRules *);
int FUN_000ee3e8(void *);
void FUN_000ffb3c(ScoreSprite *, bool);
void FUN_000ffc3c(ScoreSprite *, int);
void FUN_0010d4a8(ScoreText *);
void FUN_001e9c00(NamePanel *);
void FUN_001e9e80(NamePanel *, int);
const char *FUN_001fea10(int, int, int);
}

static inline ScoreVec4 Scale(const ScoreVec4 &v, float s)
{
    ScoreVec4 r;
    FUN_00022498(&r, &v, s);
    return r;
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

static inline void SetTile(NamePanel *self, int i, int n)
{
    self->sprite[i]->SetTile(DAT_002ec980[i].tile + n);
}

static inline int Cell(int first, int cols, int row) { return first + cols * row; }
static inline void ShowSprite(NamePanel *self, int i, bool off) { FUN_000ffb3c(self->sprite[i], off); }
static inline NamePlayer *GetPlayer(int i) { return DAT_003386b0->player[i]; }

/* Lays the panel out for singles or for a long match, then writes the score and the names. */
extern "C" void FUN_001e8bc4(NamePanel *self)
{
    bool half = FUN_000def58(DAT_00338b44);
    int shown = DAT_00338b44->Shown();
    int count = self->lastSetOnly ? 1 : self->count;
    int *won = self->sets;
    int (*result)[NAME_SETS] = self->resultGame;
    int ball2 = 4;
    int shade2 = 2;
    int ball4 = 24;
    int shade4 = 20;
    int sets = 48;
    int games = 54;
    int line = 63;
    int tie = 61;
    int serve = 85;
    int rank = 87;
    int text = 0;
    int grade2 = 10;
    int rank2 = 8;
    int geta2 = 14;
    self->time = 0;
    int cols;
    for (unsigned i = 0; i < 8; i++)
        self->part[i]->Show(1);
    if (count > 3) {
        self->part[5 + shown]->Show(0);
        self->part[7]->Show(0);
        ball4 = 123;
        shade4 = 119;
        sets = 154;
        games = 156;
        line = 181;
        tie = 171;
        serve = 150;
        cols = 5;
        rank = 152;
        text = 6;
        self->unk42c = 5;
        self->unk430 = 6;
        grade2 = 109;
        rank2 = 107;
        geta2 = 113;
        self->unk434 = 99;
        ball2 = 103;
        shade2 = 101;
        self->unk438 = 115;
    } else {
        self->part[shown]->Show(0);
        self->part[2]->Show(0);
        if (DAT_00338b44->Shown()) {
            self->part[3]->Show(1);
            self->part[4]->Show(0);
            serve = 94;
            rank = 96;
        } else {
            self->part[3]->Show(0);
            self->part[4]->Show(1);
        }
        cols = 1;
        self->unk42c = 0;
        self->unk430 = 1;
        self->unk434 = 0;
        self->unk438 = 16;
        if (count > 1) {
            games = 64;
            line = 79;
            cols = 3;
            tie = 73;
            for (int i = 54; i <= 63; i++) {
                if (self->sprite[i])
                    FUN_000ffb3c(self->sprite[i], 1);
            }
            for (int i = 64; i <= 81; i++) {
                if (self->sprite[i])
                    FUN_000ffb3c(self->sprite[i], 0);
            }
        } else {
            for (int i = 64; i <= 81; i++) {
                if (self->sprite[i])
                    FUN_000ffb3c(self->sprite[i], 1);
            }
            for (int i = 54; i <= 63; i++) {
                if (self->sprite[i])
                    FUN_000ffb3c(self->sprite[i], 0);
            }
        }
    }
    int server = DAT_00338ac4 ? DAT_00338ac4->side : 0;
    bool left = DAT_003417b8[server].slot.unkec != 0;
    if (!shown) {
        for (int i = 0; i < 2; i++) {
            FUN_000ffb3c(self->sprite[ball2 + i], server != i);
            FUN_000ffc3c(self->sprite[ball2 + i], -10);
            self->sprite[ball2 + i]->SetTile(DAT_002ec980[ball2 + i].Tile(i == server && left));
            FUN_000ffc3c(self->sprite[shade2 + i], -11);
        }
    } else {
        for (int i = 0; i < 4; i++) {
            FUN_000ffb3c(self->sprite[ball4 + i], server != i);
            FUN_000ffc3c(self->sprite[ball4 + i], -10);
            self->sprite[ball4 + i]->SetTile(DAT_002ec980[ball4 + i].Tile(i == server && left));
            FUN_000ffc3c(self->sprite[shade4 + i], -11);
        }
    }
    for (int side = 0; side < 2; side++) {
        for (int j = 0; j < ScoreDigits(count); j++) {
            int i = sets + side * (count > 3 ? 1 : 3) + j;
            self->sprite[i]->SetTile(DAT_002ec980[i].Tile(won[side]));
            if (j != 2)
                self->sprite[i]->color = 0x802a237f;
            if (j > 0)
                FUN_000ffb3c(self->sprite[i], 1);
        }

        for (int k = 0; k < cols; k++) {
            {
                int i = line + k;
                FUN_000ffb3c(self->sprite[i], half || k != count - 1);
            }

            int col = self->lastSetOnly ? self->count - 1 : k;
            if (k < count) {
                int cell = games + k;
                for (int j = 0; j < ScoreDigits(count); j++) {
                    int i = cell + cols * (side * ScoreDigits(count)) + j;
                    ScoreSprite *&s = self->sprite[i];
                    FUN_000ffb3c(s, 0);
                    s->SetTile(DAT_002ec980[i].tile + result[side][col]);
                    if (j != 2)
                        s->color = 0x80004b7f;
                    if (j > 0)
                        FUN_000ffb3c(s, 1);
                    ShowSprite(self, Cell(cell, cols, 2), 0);
                }
            } else {
                int cell = games + k;
                int i = cell + side * cols;
                ScoreSprite *&s = self->sprite[i];
                FUN_000ffb3c(s, half);
                s->SetTile(DAT_002ec980[i].tile + 10);
                s->color = 0x80004b7f;
                ShowSprite(self, Cell(cell, cols, 2), 1);
            }
            int i = tie + k + side * cols;
            if (self->tally[side][col] >= 0) {
                ScoreSprite *&s = self->sprite[i];
                FUN_000ffb3c(s, 0);
                s->SetTile(self->tally[side][col] + DAT_002ec980[i].tile);
            } else {
                FUN_000ffb3c(self->sprite[i], 1);
            }
        }
    }
    FUN_000ffb3c(self->sprite[63], 1);
    for (int i = 0; i < 2; i++) {
        FUN_000ffb3c(self->sprite[rank + i], 1);
        FUN_000ffb3c(self->sprite[serve + i], 1);
        if (self->showRank) {
            FUN_000ffb3c(self->sprite[rank + i], 0);
            self->sprite[rank + i]->SetTile(self->rank[i] + DAT_002ec980[rank + i].tile);
        } else if (DAT_003386b0->state != 8) {
            int control = DAT_003386b0->player[DAT_00338b44->server]->control;
            FUN_000ffb3c(self->sprite[serve + i], 0);
            self->sprite[serve + i]->SetTile(DAT_002ec980[serve + i].Tile(control != i));
        }
    }
    ColorPair color = DAT_002ed2ac;
    if (!shown) {
        for (int i = 0; i < 2; i++) {
            NamePlayer *player = GetPlayer(i);
            NameSlot *slot = &DAT_003417b8[i].slot;
            int place = slot->rank;
            int dani = slot->dani;
            const char *name = slot->name;
            int level = FUN_000ee3e8(player->param);
            if (DAT_0034a678 == 49) {
                if (dani != 15 && DAT_003386b0->state != 9 && DAT_003386b0->player[i]->control == 1)
                    dani = 17;
            } else if (DAT_0034a678 == 68) {
                if (slot->unk0e == 1)
                    name = FUN_001fea10(7, 0, slot->unk20);
                else if (slot->unkc8)
                    name = FUN_001fea10(12, 0, slot->ids[0]);
            }
            SetText(self->text[text + i], name, 0);
            SetShadow(self->text[text + i], color.c[i]);
            if (DAT_0034a678 == 68) {
                FUN_000ffb3c(self->sprite[grade2 + i], 1);
                FUN_000ffb3c(self->sprite[rank2 + i], 0);
                SetTile(self, rank2 + i, place);
            } else {
                FUN_000ffb3c(self->sprite[rank2 + i], 1);
                FUN_000ffb3c(self->sprite[grade2 + i], 0);
                SetTile(self, grade2 + i, dani);
            }
            SetTile(self, geta2 + i, level);
        }
    } else {
        FUN_001e9e80(self, 1);
    }
    FUN_001e9c00(self);
}
