/* HSTMATCH module=hstp_trans_main.prx start=0x000d8c34 end=0x000d8d50 symbol=FUN_000d8c34 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/effect_gauge_update_000d4f44.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the EffectSet of hst/effect_set.h and the loop indexes its slots; exact match verified; names and types await human review. */
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern "C" {
extern PlayerList *DAT_003e19f0;
extern float DAT_003ea654;
void FUN_00055be8(EffectModel *, void *);
void FUN_00059b34(EffectModel *, int, float);
void FUN_00059c1c(EffectModel *, float, int);
void FUN_00059e58(EffectModel *);
void FUN_0005fec8(EffectModel *);
void FUN_0005ff00(EffectModel *, float);
void *FUN_0009575c(void *);
}

/* One step: shows how full the gauge of each player is by the effect of the player. */
extern "C" void FUN_000d8c34(EffectSet *self)
{
    for (int i = 0; i < EFFECT_SLOTS; i++) {
        SlotPlayer *player = DAT_003e19f0->players[i];
        if (player) {
            float ratio = (float)player->unk41c / DAT_003ea654; /* gauge fraction */
            if (ratio == 0.0f) {
                FUN_00059c1c(&self->slots[i].effect, 0.0f, -1);
                FUN_0005ff00(&self->slots[i].effect, 0.0f);
                FUN_00059b34(&self->slots[i].effect, -1, 0.0f);
            } else if (ratio == 1.0f) {
                FUN_00059b34(&self->slots[i].effect, -1, 33.0f);
            }
            FUN_00055be8(&self->slots[i].effect, FUN_0009575c(player->model));
            FUN_00059e58(&self->slots[i].effect);
            FUN_0005fec8(&self->slots[i].effect);
            self->slots[i].unk80 = self->slots[i].unk104;
        }
    }
}
