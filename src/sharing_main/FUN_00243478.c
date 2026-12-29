/* HSTMATCH module=hstp_trans_main.prx start=0x00243478 end=0x00243484 symbol=FUN_00243478 lang=c99 */
/* Clone of src/eboot/FUN_00233378.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x1e0; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x1e0];
  u32 unk1e0;
} Target;

u32 FUN_00243478(Target **slot)
{
  return (*slot)->unk1e0;
}
