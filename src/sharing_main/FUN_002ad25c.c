/* HSTMATCH module=hstp_trans_main.prx start=0x002ad25c end=0x002ad26c symbol=FUN_002ad25c lang=c99 */
/* Clone of src/eboot/FUN_0029e0e0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x8 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x8];
  int unk8;
  char pad0c[0x1c];
  u32 unk28;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

bool FUN_002ad25c(Owner *self)
{
  return self->target->unk8 != 0;
}
