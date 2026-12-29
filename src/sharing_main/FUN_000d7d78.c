/* HSTMATCH module=hstp_trans_main.prx start=0x000d7d78 end=0x000d7e04 symbol=FUN_000d7d78 lang=c99 */
/* Clone of src/eboot/FUN_000d40b4.c (hstclone.py tag x23) corrected by an AI agent (Codex, gpt-6.3-astra): index the player and effect slot together; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern PlayerList *DAT_003e19f0;
extern void FUN_0005ffd8();

void FUN_000d7d78(EffectSet *self)
{
  int i;

  i = 0;
  do {
    if ((DAT_003e19f0->players[i] != 0) &&
       (self->unk7a0[i] != 0)) {
      FUN_0005ffd8(self->slots[i].unk90,0);
    }
    i += 1;
  } while (i < EFFECT_SLOTS);
}
