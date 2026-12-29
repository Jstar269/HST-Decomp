/* HSTMATCH module=hstp_trans_main.prx start=0x000986c0 end=0x000987e4 symbol=FUN_000986c0 lang=c99 */
/* Clone of src/eboot/store_record_flag_gated_00096588.c (hstclone.py tag c20s) corrected by an AI agent (Codex, gpt-6.3-astra): copy into SlotRow with the world value in the last field, and by an AI agent (Claude Code, claude-opus-5-6): keep the first store of the stamp field; exact match verified; names and types await human review. */
#include "hst/player_record.h"

extern u8 DAT_003e19f8;
extern SlotWorld *DAT_003e1e30;
extern u32 FUN_00098564(SlotPlayer *, int);
extern void FUN_00098af8(SlotRow *);
extern SlotRow *FUN_000c8538(SlotWorld *, int);

void FUN_000986c0(SlotPlayer *player, SlotRecord *s)
{
  int ok;
  SlotRow *row;
  SlotRecord *d;

  ok = DAT_003e19f8 != 0;
  if (ok) {
    ok = (player->unk1b4 != 0) ^ 1;
  }
  if (ok && DAT_003e1e30 != 0 && FUN_00098564(player, 0) != 0) {
    row = FUN_000c8538(DAT_003e1e30, player->index);
    d = &row->rec;
    d->a = s->a;
    d->b = s->b;
    d->c0 = s->c0;
    d->c1 = s->c1;
    d->c2 = s->c2;
    d->c3 = s->c3;
    d->d0 = s->d0;
    d->d1 = s->d1;
    d->d2 = s->d2;
    d->d3 = s->d3;
    d->d4 = s->d4;
    d->d4 = DAT_003e1e30->unk780;
    FUN_00098af8(row);
  }
}
