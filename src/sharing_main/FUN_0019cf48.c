/* HSTMATCH module=hstp_trans_main.prx start=0x0019cf48 end=0x0019cf54 symbol=FUN_0019cf48 lang=c99 */
/* Clone of src/eboot/FUN_00190738.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0xac field; exact match verified; names and types await human review. */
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

u8 FUN_0019cf48(Owner *self)
{
  return self->target->unkac;
}
