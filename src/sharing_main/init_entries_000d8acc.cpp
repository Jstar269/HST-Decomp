/* HSTMATCH module=hstp_trans_main.prx start=0x000d8acc end=0x000d8c34 symbol=FUN_000d8acc lang=c++ data=0x0037d2bc */
/* Reconstruction by an AI agent (port of src/eboot/init_entries_000d4ddc.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the EffectSet of hst/effect_set.h and the loop indexes its slots; the string literals are defined in place (data=); exact match verified; names and types await human review. */
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern "C" {
extern PlayerList *DAT_003e19f0;
extern char DAT_0037d300[];
void *FUN_00000bcc(int);
void *FUN_00054098(void *);
void *FUN_0005697c(void *);
void FUN_0005427c(void *, const char *, const char *, int, int, int, int);
void FUN_00056a58(void *, const char *, int);
void FUN_00058090(EffectModel *, int, void *, int);
void FUN_000587ac(float, EffectModel *, int, int);
void FUN_00059ba8(float, EffectModel *, int);
void FUN_00059ac0(EffectModel *, int, int);
void FUN_00059d68(EffectModel *, int);
}

/* Loads the resources of the charge effect and sets up the effect of each player there is. */
extern "C" void FUN_000d8acc(EffectSet *self)
{
    void *mem = FUN_00000bcc(0x30);
    if (mem != 0)
        mem = FUN_00054098(mem);
    self->unk3c = mem;
    mem = FUN_00000bcc(0x10);
    if (mem != 0)
        mem = FUN_0005697c(mem);
    self->unk40 = mem;
    FUN_0005427c(self->unk3c, "data/menu/game_eff/charge/charge.i3r", "data/menu/game_eff/charge/", 0, 0, 0, 0);
    FUN_00056a58(self->unk40, DAT_0037d300, 0);
    for (int i = 0; i < EFFECT_SLOTS; i++) {
        if (DAT_003e19f0->players[i] != 0) {
            self->slots[i].effect.SetResource(self->unk3c);
            FUN_00058090(&self->slots[i].effect, 0, self->unk40, 0);
            FUN_000587ac(0.0f, &self->slots[i].effect, 0, 0);
            FUN_00059ba8(1.0f, &self->slots[i].effect, -1);
            self->slots[i].unkc4 = 1.0f;
            FUN_00059ac0(&self->slots[i].effect, 1, -1);
            self->slots[i].unkc0 = 1;
            FUN_00059d68(&self->slots[i].effect, -1);
            self->slots[i].unkd0 = self->slots[i].unkc4;
        }
    }
}
