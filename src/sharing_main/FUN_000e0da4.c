/* HSTMATCH module=hstp_trans_main.prx start=0x000e0da4 end=0x000e0e68 symbol=FUN_000e0da4 lang=c99 */
/* Clone of src/eboot/FUN_000dcca0.c (hstclone.py tag c30) corrected by an AI agent (Codex, gpt-6.3-astra): use the player index and current totals; exact match verified; names and types await human review. */
#include "hst/player_record.h"

typedef struct Counter {
    char pad00[0x8c];
    int unk8c;
} Counter;

extern PlayerList *DAT_003e19f0;
extern SlotPlayer *FUN_00089f84();

void FUN_000e0da4(Counter *self,int param_2,int param_3)
{
  SlotPlayer *player;

  if (0 < param_3) {
    self->unk8c = self->unk8c + param_3;
  }
  player = FUN_00089f84(DAT_003e19f0);
  if (param_2 == player->index) {
    if (self->unk8c == 1) {
      DAT_003e19f0->totals->unk1ec =
           DAT_003e19f0->totals->unk1ec + param_3;
    }
    if (self->unk8c == 2) {
      DAT_003e19f0->totals->unk208 =
           DAT_003e19f0->totals->unk208 + param_3;
    }
  }
  if (param_3 < 0) {
    self->unk8c = self->unk8c + param_3;
  }
}
