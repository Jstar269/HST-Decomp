/* HSTMATCH module=hstp_trans_main.prx start=0x000c4a80 end=0x000c4bd4 symbol=FUN_000c4a80 lang=c99 rodata=0x002d0390 */
/* Clone of src/eboot/c13e0_dispatch_000c13e0.c (hstclone.py tag dsn45) corrected by an AI agent (Codex, gpt-6.3-astra): dispatched savedata layouts through DataPack and its entry count; exact match verified; names and types await human review. */
#include "hst/data_pack.h"

extern int FUN_000c4658(DataPack *, int);

void FUN_000c4a80(DataPack *self)
{
  int layout;

  switch (self->mode) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 5:
  case 6:
  case 7:
  case 8:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
    self->unk40 = 9;
    break;
  case 4:
  case 9:
    layout = self->unk40;
    switch (layout) {
    case 3:
    {
      if (self->param.result != -0x7feefcd9) {
        self->unk44 = 0;
      }
      FUN_000c4658(self,4);
      break;
    }
    case 4:
    {
      if (self->mode == 4) {
        FUN_000c4658(self,5);
      }
      else {
        FUN_000c4658(self,6);
      }
      break;
    }
    case 5:
    {
      if (self->entries.size != 0) {
        self->unk44 = 0;
        if (self->entries.size == 1) {
          self->unk694 = 3;
        }
        else {
          self->unk694 = 2;
        }
        FUN_000c4658(self,5);
      }
      else {
        self->unk40 = 9;
      }
      break;
    }
    case 6:
    {
      if (self->entries.size != 0) {
        if (self->entries.size == 1) {
          self->unk694 = 3;
        }
        else {
          self->unk694 = 2;
        }
        FUN_000c4658(self,6);
      }
      else {
        self->unk40 = 9;
      }
      break;
    }
    }
  }
  return;
}
