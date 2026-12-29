/* HSTMATCH module=hstp_trans_main.prx start=0x001c4f58 end=0x001c4fe8 symbol=FUN_001c4f58 lang=c99 */
/* Clone of src/eboot/FUN_001b7298_001b7298.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/inst_obj.h"

extern int DAT_003eaad8;
extern int FUN_001c0bb0(int *, int);

void FUN_001c4f58(InstObj *self, int mode)
{
  int result = 10;
  int flag = 0;

  if (self->unk90 != 0 && self->unk93 != 0)
    flag = 1;
  switch (mode) {
  case 5:
    result = 9;
    break;
  case 4:
  case 3:
    result = flag ? 9 : 0x18;
    break;
  default:
    break;
  }
  result = FUN_001c0bb0(&DAT_003eaad8, result);
  self->unk58 = result;
}
