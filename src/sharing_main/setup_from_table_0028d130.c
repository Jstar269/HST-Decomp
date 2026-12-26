/* HSTMATCH module=hstp_trans_main.prx start=0x0028d130 end=0x0028d238 symbol=FUN_0028d130 lang=c99 */
/* Reconstruction by an AI agent: port of setup_from_table_0027be4c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003a73f4[];
extern const char DAT_003a7420[];
extern const char DAT_003a7434[];
extern void FUN_0028d238(const char *, ...);
#include "hst/types.h"
#include "hst/table_player.h"

extern TableRec *DAT_003f3b14;
extern int FUN_0028dae4(TablePlayer *, int);
extern void FUN_0028d378(TablePlayer *);
extern void FUN_0028dc78(TablePlayer *, int);
extern void FUN_0001ef14(TablePlayer *, int);

/* Reset the player, pick the first record with the given key (and a positive count) and start it. */
void FUN_0028d130(TablePlayer *self, int key, s32 param_3)
{
  int found;
  int i;

  self->unk68 = param_3;
  self->time = 0;
  self->offset = 0;
  found = -1;
  for (i = 0; i < TABLE_REC_COUNT; i++) {
    TableRec *rec = &DAT_003f3b14[i];
    if (key == rec->key
        && 0 < rec->unk3c) {
      found = FUN_0028dae4(self, i);
      if (0 <= found)
        break;
      if (!(found >= 0)) { FUN_0028d238(DAT_003a73f4, DAT_003a7420, DAT_003a7434, 191); for (;;) {} }
    }
  }
  self->cur = -1;
  FUN_0028d378(self);
  FUN_0028dc78(self, found);
  FUN_0001ef14(self, 1);
  self->active = 1;
}
