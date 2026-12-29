/* HSTMATCH module=EBOOT.BIN start=0x000d4f44 end=0x000d5060 symbol=FUN_000d4f44 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the EffectSet of hst/effect_set.h and the loop indexes its slots; exact match verified; names and types await human review. */
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern "C" {
extern PlayerList *DAT_003386b0;
extern float DAT_00341314;
void FUN_000550c8(EffectModel *, void *);
void FUN_00058e50(EffectModel *, int, float);
void FUN_00058f38(EffectModel *, float, int);
void FUN_00059174(EffectModel *);
void FUN_0005f0d8(EffectModel *);
void FUN_0005f110(EffectModel *, float);
void *FUN_00093838(void *);
}

/* One step: shows how full the gauge of each player is by the effect of the player. */
extern "C" void FUN_000d4f44(EffectSet *self)
{
    for (int i = 0; i < EFFECT_SLOTS; i++) {
        SlotPlayer *player = DAT_003386b0->players[i];
        if (player) {
            float ratio = (float)player->unk41c / DAT_00341314; /* gauge fraction */
            if (ratio == 0.0f) {
                FUN_00058f38(&self->slots[i].effect, 0.0f, -1);
                FUN_0005f110(&self->slots[i].effect, 0.0f);
                FUN_00058e50(&self->slots[i].effect, -1, 0.0f);
            } else if (ratio == 1.0f) {
                FUN_00058e50(&self->slots[i].effect, -1, 33.0f);
            }
            FUN_000550c8(&self->slots[i].effect, FUN_00093838(player->model));
            FUN_00059174(&self->slots[i].effect);
            FUN_0005f0d8(&self->slots[i].effect);
            self->slots[i].unk80 = self->slots[i].unk104;
        }
    }
}
