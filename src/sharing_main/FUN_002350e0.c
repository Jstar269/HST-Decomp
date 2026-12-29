/* HSTMATCH module=hstp_trans_main.prx start=0x002350e0 end=0x002350ec symbol=FUN_002350e0 lang=c99 */
/* Clone of src/eboot/FUN_00225b6c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x30 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x30];
  u32 unk30;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

extern void FUN_000fc200();

void FUN_002350e0(Owner *self)
{
  FUN_000fc200(self->target->unk30);
}
