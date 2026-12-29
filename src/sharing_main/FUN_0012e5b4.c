/* HSTMATCH module=hstp_trans_main.prx start=0x0012e5b4 end=0x0012e644 symbol=FUN_0012e5b4 lang=c99 */
/* Clone of src/eboot/FUN_001233e0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/match_input.h"

extern int DAT_003e47dc;
extern int DAT_003e47e0;

/* Mode handler: mode 8 resets the flag bytes and two globals. */
int FUN_0012e5b4(MatchInput *self, int mode)
{
  switch (mode) {
  case 0:
  case 1:
    break;
  case 8:
    self->unk8c = 0;
    self->unk7a = 1;
    self->unk7b = 0;
    self->unk7c = 0;
    DAT_003e47dc = 0;
    DAT_003e47e0 = 0;
    break;
  case 9:
  case 10:
  case 11:
  case 14:
  case 15:
    break;
  default:
    break;
  }
  return 0;
}
