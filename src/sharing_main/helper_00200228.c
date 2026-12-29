/* HSTMATCH module=hstp_trans_main.prx start=0x00200228 end=0x00200290 symbol=FUN_00200228 lang=c99 */
/* Clone of src/eboot/helper_001f1e24.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: materialized the zero-float guard result with a default-true flag; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/prize_screen.h"

typedef struct FloatHost {
  char pad00[0xc];
  float unkc;               /* 0xc */
} FloatHost;

extern FloatHost * DAT_003daec4;
extern void FUN_00202d34();
extern void FUN_002031c4();
extern void FUN_00207bd0();

/* Per-frame update: calls the helper only while the global's float at 0xc is zero, then the shared steps. */
void FUN_00200228(PrizeScreen *self)
{
  int should_call = 1;
  if (DAT_003daec4->unkc != 0.0f) {
    should_call = 0;
  }
  if (should_call != 0) {
    FUN_00207bd0(self);
  }
  FUN_002031c4(self);
  FUN_00202d34(self);
}
