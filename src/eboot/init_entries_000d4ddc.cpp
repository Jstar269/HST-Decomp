/* HSTMATCH module=EBOOT.BIN start=0x000d4ddc end=0x000d4f44 symbol=FUN_000d4ddc lang=c++ data=0x002d67cc */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the EffectSet of hst/effect_set.h and the loop indexes its slots; the string literals are defined in place (data=); exact match verified; names and types await human review. */
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern "C" {
extern PlayerList *DAT_003386b0;
extern char DAT_002d6810[];
void *FUN_00000bcc(int);
void *FUN_000535d8(void *);
void *FUN_00055dd0(void *);
void FUN_000537bc(void *, const char *, const char *, int, int, int, int);
void FUN_00055eac(void *, const char *, int);
void FUN_0005743c(EffectModel *, int, void *, int);
void FUN_00057b58(float, EffectModel *, int, int);
void FUN_00058ec4(float, EffectModel *, int);
void FUN_00058ddc(EffectModel *, int, int);
void FUN_00059084(EffectModel *, int);
}

/* Loads the resources of the charge effect and sets up the effect of each player there is. */
extern "C" void FUN_000d4ddc(EffectSet *self)
{
    void *mem = FUN_00000bcc(0x30);
    if (mem != 0)
        mem = FUN_000535d8(mem);
    self->unk3c = mem;
    mem = FUN_00000bcc(0x10);
    if (mem != 0)
        mem = FUN_00055dd0(mem);
    self->unk40 = mem;
    FUN_000537bc(self->unk3c, "data/menu/game_eff/charge/charge.i3r", "data/menu/game_eff/charge/", 0, 0, 0, 0);
    FUN_00055eac(self->unk40, DAT_002d6810, 0);
    for (int i = 0; i < EFFECT_SLOTS; i++) {
        if (DAT_003386b0->players[i] != 0) {
            self->slots[i].effect.SetResource(self->unk3c);
            FUN_0005743c(&self->slots[i].effect, 0, self->unk40, 0);
            FUN_00057b58(0.0f, &self->slots[i].effect, 0, 0);
            FUN_00058ec4(1.0f, &self->slots[i].effect, -1);
            self->slots[i].unkc4 = 1.0f;
            FUN_00058ddc(&self->slots[i].effect, 1, -1);
            self->slots[i].unkc0 = 1;
            FUN_00059084(&self->slots[i].effect, -1);
            self->slots[i].unkd0 = self->slots[i].unkc4;
        }
    }
}
