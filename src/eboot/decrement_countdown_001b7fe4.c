/* HSTMATCH module=EBOOT.BIN start=0x001b7fe4 end=0x001b8050 symbol=FUN_001b7fe4 lang=c99 */
/* Clone of src/sharing_main/decrement_countdown_001c5ca4.c (hstclone.py tag u6cr5e): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: typed the fields and retained state as the second helper argument; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_0034179c;
extern u32 FUN_001b1c44(const void *, int);
extern int FUN_001b1f7c(const void *, int);

typedef struct Obj_001b7fe4 {
  char pad0[0x64];
  int state;
  char pad1[0x20];
  int count;
} Obj_001b7fe4;

void FUN_001b7fe4(Obj_001b7fe4 *param_1)
{
  int iVar1;
  
  if (param_1->state >= 0) {
    if (FUN_001b1f7c(&DAT_0034179c,param_1->state) == 0) {
      param_1->state = -1;
    }
  }
  iVar1 = param_1->count;
  if ((0 < iVar1) && ((param_1->count = iVar1 + -1), iVar1 + -1 < 1)) {
    FUN_001b1c44(&DAT_0034179c,0x45);
  }
}
