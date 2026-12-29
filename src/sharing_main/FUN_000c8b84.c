/* HSTMATCH module=hstp_trans_main.prx start=0x000c8b84 end=0x000c8b94 symbol=FUN_000c8b84 lang=c99 */
/* Clone of src/eboot/FUN_000c5100.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x784 and its 0x4 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x4];
  u8 unk4;
} Target;

typedef struct {
  char pad00[0x784];
  Target *target;
} Owner;

void FUN_000c8b84(Owner *self)
{
  self->target->unk4 = 1;
}
