/* HSTMATCH module=hstp_trans_main.prx start=0x00166e1c end=0x00166ff4 symbol=FUN_00166e1c lang=c99 */
/* Clone of src/eboot/flag_scan_0015a844.c (hstclone.py tag c064507) corrected by an AI agent (Codex, gpt-6.3-astra): selected the first available hint using the profile flags and typed scan state; exact match verified; names and types await human review. */
#include "hst/profile_data.h"

typedef struct HintScan {
  int unk00;
  unsigned int hint;
  unsigned int unk08;
  char pad0c[0xc];
  unsigned int noHint;
  unsigned char unk1c;
} HintScan;

extern ProfileData *DAT_003e9740;
extern unsigned char DAT_003e9748;
extern void FUN_00167c4c(HintScan *, unsigned int, int, int);
extern int FUN_00169714(HintScan *, unsigned int);

unsigned int FUN_00166e1c(HintScan *self)
{
  signed char flags;
  unsigned int result;

  self->noHint = 0;
  self->unk1c = 1;
  self->unk08 = 0x5a;
  flags = (signed char)DAT_003e9740->flag_bits;
  if (DAT_003e9748 != 0) {
    self->hint = 0xffffffff;
    FUN_00167c4c(self,1,1,1);
    result = 0xd0;
  }
  else {
    if ((flags & 1) && FUN_00169714(self,0xd0) == 0) {
      self->hint = 0xd0;
      FUN_00167c4c(self,self->hint,0,1);
    }
    else if ((flags & 2) && FUN_00169714(self,0xd1) == 0) {
      self->hint = 0xd1;
      FUN_00167c4c(self,self->hint,0,1);
    }
    else if ((flags & 4) && FUN_00169714(self,0xd2) == 0) {
      self->hint = 0xd2;
      FUN_00167c4c(self,self->hint,0,1);
    }
    else if ((flags & 8) && FUN_00169714(self,0xd3) == 0) {
      self->hint = 0xd3;
      FUN_00167c4c(self,self->hint,0,1);
    }
    else if ((flags & 0x10) && FUN_00169714(self,0xd4) == 0) {
      self->hint = 0xd4;
      FUN_00167c4c(self,self->hint,0,1);
    }
    else {
      self->hint = 0xffffffff;
      self->noHint = 1;
    }
    result = self->hint;
  }
  return result;
}
