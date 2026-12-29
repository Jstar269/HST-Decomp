/* HSTMATCH module=hstp_trans_main.prx start=0x0027d46c end=0x0027d478 symbol=FUN_0027d46c lang=c99 */
/* Clone of src/eboot/FUN_001da1bc.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x58 and its 0xdc field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0xdc];
  u32 unkdc;
} Target;

typedef struct {
  char pad00[0x58];
  Target *target;
} Owner;

u32 FUN_0027d46c(Owner *self)
{
  return self->target->unkdc;
}
