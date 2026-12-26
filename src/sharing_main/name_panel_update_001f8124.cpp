/* HSTMATCH module=hstp_trans_main.prx start=0x001f8124 end=0x001f86b0 symbol=FUN_001f8124 lang=c++ */
/* Reconstruction by an AI agent: port of name_panel_update_001e9e80.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/name_panel.h"

extern "C" {
extern ScoreSpriteDef DAT_003948ac[];
extern const ColorPair DAT_003951ec;
extern NameRules *DAT_003e1e84;
extern NameGame *DAT_003e19f0;
extern NameSetup DAT_003eaaf0[NAME_COUNT];
extern int DAT_003f39a8;                /* game mode */
void FUN_000224c0(ScoreVec4 *out, const ScoreVec4 *v, float s);
int FUN_000f3ab0(void *);
void FUN_00105470(ScoreSprite *, bool);
void FUN_00113a50(ScoreText *);
const char *FUN_0020d1e0(int, int, int);
}

static inline ScoreVec4 Scale(const ScoreVec4 &v, float s)
{
    ScoreVec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline void SetText(ScoreText *text, const char *s, int align)
{
    text->text = s;
    text->align = align;
    FUN_00113a50(text);
}

/* The setter of the shadow, as the text class has it. */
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
    self->sprite[i]->SetTile(DAT_003948ac[i].tile + n);
}

static inline NamePlayer *GetPlayer(int i) { return DAT_003e19f0->player[i]; }

/* Writes the names of the players and, every other second, shows their grades in place of them. */
extern "C" void FUN_001f8124(NamePanel *self, int redraw)
{
    if (DAT_003e1e84->Shown()) {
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
            ColorPair color = DAT_003951ec;
            for (int i = 0; i < NAME_COUNT; i++) {
                NamePlayer *player = GetPlayer(i);
                NameSlot *slot = &DAT_003eaaf0[i].slot;
                int dani = slot->dani;
                int place = slot->rank;
                const char *name = slot->name;
                int param = FUN_000f3ab0(player->param);
                if (DAT_003f39a8 == 49) {
                    if (dani != 15 && DAT_003e19f0->state != 9 && GetPlayer(i)->control == 1)
                        dani = 17;
                } else if (DAT_003f39a8 == 68) {
                    if (slot->unk0e == 1)
                        name = FUN_0020d1e0(7, 0, slot->unk20);
                    else if (slot->unkc8)
                        name = FUN_0020d1e0(12, 0, slot->ids[0]);
                }
                if (self->time < NAME_PERIOD / 2) {
                    SetText(self->text[text + i], name, 0);
                    SetShadow(self->text[text + i], color.c[i % 2]);
                    FUN_00105470(self->sprite[plate + i], 1);
                    FUN_00105470(self->sprite[rank + i], 1);
                    FUN_00105470(self->sprite[grade + i], 1);
                    FUN_00105470(self->sprite[geta + i], 1);
                } else {
                    SetText(self->text[text + i], name, 0);
                    SetShadow(self->text[text + i], 0);
                    FUN_00105470(self->sprite[plate + i], 0);
                    if (DAT_003f39a8 == 68) {
                        FUN_00105470(self->sprite[grade + i], 1);
                        FUN_00105470(self->sprite[rank + i], 0);
                        SetTile(self, rank + i, place);
                    } else {
                        FUN_00105470(self->sprite[rank + i], 1);
                        FUN_00105470(self->sprite[grade + i], 0);
                        SetTile(self, grade + i, dani);
                    }
                    FUN_00105470(self->sprite[geta + i], 0);
                    SetTile(self, geta + i, param);
                }
            }
        }
    }
}
