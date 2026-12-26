/* HSTMATCH module=EBOOT.BIN start=0x001e9e80 end=0x001ea40c symbol=FUN_001e9e80 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6; started from the near-miss draft of lane big); exact match verified; names and types await human review. */
#include "hst/name_panel.h"

extern "C" {
extern ScoreSpriteDef DAT_002ec980[];
extern const ColorPair DAT_002ed2c0;
extern NameRules *DAT_00338b44;
extern NameGame *DAT_003386b0;
extern NameSetup DAT_003417b8[NAME_COUNT];
extern int DAT_0034a678;                /* game mode */
void FUN_00022498(ScoreVec4 *out, const ScoreVec4 *v, float s);
int FUN_000ee3e8(void *);
void FUN_000ffb3c(ScoreSprite *, bool);
void FUN_0010d4a8(ScoreText *);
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

static inline NamePlayer *GetPlayer(int i) { return DAT_003386b0->player[i]; }

/* Writes the names of the players and, every other second, shows their grades in place of them. */
extern "C" void FUN_001e9e80(NamePanel *self, int redraw)
{
    if (DAT_00338b44->Shown()) {
        if (self->blink)
            self->time = (self->time + 1) % NAME_PERIOD;
        if ((self->blink && self->time % (NAME_PERIOD / 2) == 0) || redraw) {
            int sets = self->lastSetOnly ? 1 : self->count;
            int plate = 44;
            int text = 2;
            int grade = 36;
            int rank = 32;
            int geta = 40;
            if (sets > 3) {
                plate = 143;
                text = 8;
                grade = 135;
                rank = 131;
                geta = 139;
            }
            ColorPair color = DAT_002ed2c0;
            for (int i = 0; i < NAME_COUNT; i++) {
                NamePlayer *player = GetPlayer(i);
                NameSlot *slot = &DAT_003417b8[i].slot;
                int dani = slot->dani;
                int place = slot->rank;
                const char *name = slot->name;
                int param = FUN_000ee3e8(player->param);
                if (DAT_0034a678 == 49) {
                    if (dani != 15 && DAT_003386b0->state != 9 && GetPlayer(i)->control == 1)
                        dani = 17;
                } else if (DAT_0034a678 == 68) {
                    if (slot->unk0e == 1)
                        name = FUN_001fea10(7, 0, slot->unk20);
                    else if (slot->unkc8)
                        name = FUN_001fea10(12, 0, slot->ids[0]);
                }
                if (self->time < NAME_PERIOD / 2) {
                    SetText(self->text[text + i], name, 0);
                    SetShadow(self->text[text + i], color.c[i % 2]);
                    FUN_000ffb3c(self->sprite[plate + i], 1);
                    FUN_000ffb3c(self->sprite[rank + i], 1);
                    FUN_000ffb3c(self->sprite[grade + i], 1);
                    FUN_000ffb3c(self->sprite[geta + i], 1);
                } else {
                    SetText(self->text[text + i], name, 0);
                    SetShadow(self->text[text + i], 0);
                    FUN_000ffb3c(self->sprite[plate + i], 0);
                    if (DAT_0034a678 == 68) {
                        FUN_000ffb3c(self->sprite[grade + i], 1);
                        FUN_000ffb3c(self->sprite[rank + i], 0);
                        SetTile(self, rank + i, place);
                    } else {
                        FUN_000ffb3c(self->sprite[rank + i], 1);
                        FUN_000ffb3c(self->sprite[grade + i], 0);
                        SetTile(self, grade + i, dani);
                    }
                    FUN_000ffb3c(self->sprite[geta + i], 0);
                    SetTile(self, geta + i, param);
                }
            }
        }
    }
}
