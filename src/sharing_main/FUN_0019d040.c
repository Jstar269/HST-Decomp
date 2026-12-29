/* HSTMATCH module=hstp_trans_main.prx start=0x0019d040 end=0x0019d04c symbol=FUN_0019d040 lang=c99 */
/* Clone of src/eboot/FUN_00190830.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x280 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0xac];
  u8 unkac;
  char padad[0x1d3];
  u32 unk280;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u32 FUN_0019d040(Owner *self)
{
  return self->target->unk280;
}
