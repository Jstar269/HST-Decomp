/* HSTMATCH module=hstp_trans_main.prx start=0x00138c5c end=0x00138c6c symbol=FUN_00138c5c lang=c99 */
/* Clone of src/eboot/FUN_0012d75c.c (hstclone.py tag x14): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x4 and its 0x8c field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x8c];
  int unk8c;
} Target;

typedef struct {
  char pad00[0x4];
  Target *target;
} Owner;

bool FUN_00138c5c(Owner *self)
{
  return self->target->unk8c != 0;
}
