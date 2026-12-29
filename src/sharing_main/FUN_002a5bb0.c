/* HSTMATCH module=hstp_trans_main.prx start=0x002a5bb0 end=0x002a5bbc symbol=FUN_002a5bb0 lang=c99 */
/* Clone of src/eboot/FUN_00296920.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x331 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x331];
  u8 unk331;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u8 FUN_002a5bb0(Owner *self)
{
  return self->target->unk331;
}
