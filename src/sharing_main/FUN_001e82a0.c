/* HSTMATCH module=hstp_trans_main.prx start=0x001e82a0 end=0x001e82ac symbol=FUN_001e82a0 lang=c99 */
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

u32 FUN_001e82a0(Owner *self)
{
  return self->target->unkdc;
}
