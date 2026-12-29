/* HSTMATCH module=hstp_trans_main.prx start=0x001c1978 end=0x001c1984 symbol=FUN_001c1978 lang=c99 */
/* Clone of src/eboot/FUN_001b3590.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x7dd; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x7dd];
  u8 unk7dd;
} Target;

void FUN_001c1978(Target **slot, u8 value)
{
  (*slot)->unk7dd = value;
}
