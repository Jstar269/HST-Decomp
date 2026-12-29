/* HSTMATCH module=EBOOT.BIN start=0x000d40b4 end=0x000d4140 symbol=FUN_000d40b4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent (Codex, gpt-6.3-astra): index the player and effect slot together; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/effect_set.h"
#include "hst/player_record.h"

extern PlayerList *DAT_003386b0;
extern void FUN_0005f1e8();

void FUN_000d40b4(EffectSet *self)
{
  int i;

  i = 0;
  do {
    if ((DAT_003386b0->players[i] != 0) &&
       (self->unk7a0[i] != 0)) {
      FUN_0005f1e8(self->slots[i].unk90,0);
    }
    i += 1;
  } while (i < EFFECT_SLOTS);
}
