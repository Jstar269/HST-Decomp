/* HSTMATCH module=hstp_trans_main.prx start=0x00225d64 end=0x00225de4 symbol=FUN_00225d64 lang=c99 */
/* Clone of src/eboot/FUN_00216d60_00216d60.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: placed the nonzero dispatch arm first to match the target branch layout; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_002d9e00;
extern u32 DAT_002d9e04;
extern u32 DAT_002d9e08;
extern u32 DAT_002d9e0c;
extern void FUN_00051d40();

typedef struct Obj {
  u8 unk00;          /* 0x00 set to 1 */
  char pad01[3];
  u32 sub;           /* 0x04 passed to FUN_00051d40 with the mode */
  char pad08[0x100];
  u32 value_a;       /* 0x108 */
  u32 value_b;       /* 0x10c */
} Obj;

/* Select between two modes (1 when `first` is nonzero, else 2) and load the matching pair of values. */
void FUN_00225d64(Obj *self,int first)
{
  if (first != 0) {
    FUN_00051d40(self->sub,1);
    self->value_a = DAT_002d9e04;
    self->value_b = DAT_002d9e00;
    self->unk00 = 1;
  }
  else {
    FUN_00051d40(self->sub,2);
    self->value_a = DAT_002d9e0c;
    self->value_b = DAT_002d9e08;
    self->unk00 = 1;
  }
}
