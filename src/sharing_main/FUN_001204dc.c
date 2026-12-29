/* HSTMATCH module=hstp_trans_main.prx start=0x001204dc end=0x00120568 symbol=FUN_001204dc lang=c99 rodata=0x002d15c0 */
/* Clone of src/eboot/FUN_001155c0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/pane_mode.h"

/* Per-mode boolean query; 0 while the flagged count is 1 or 2. */
int FUN_001204dc(PaneModeObj *self)
{
  if ((self->flags & 8) != 0) {
    int count = self->unk88;
    if (count > 0 && count < 3) return 0;
  }
  switch (self->mode) {
  case 1:
    return 1 < self->owner->unk68;
  case 2:
  case 5:
    return self->unk7c;
  case 6:
    return self->unk84;
  case 0:
  case 3:
  case 4:
  default:
    return 0;
  }
}
