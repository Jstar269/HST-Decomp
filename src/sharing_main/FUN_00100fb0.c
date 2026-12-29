/* HSTMATCH module=hstp_trans_main.prx start=0x00100fb0 end=0x00100fbc symbol=FUN_00100fb0 lang=c99 */
/* Clone of src/eboot/FUN_000fb874.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x98 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x98];
  u32 unk98;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u32 FUN_00100fb0(Owner *self)
{
  return self->target->unk98;
}
