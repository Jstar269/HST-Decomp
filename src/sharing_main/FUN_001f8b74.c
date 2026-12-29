/* HSTMATCH module=hstp_trans_main.prx start=0x001f8b74 end=0x001f8b80 symbol=FUN_001f8b74 lang=c99 */
/* Clone of src/eboot/FUN_001ea8d0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x424; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x424];
  u8 unk424;
} Target;

void FUN_001f8b74(Target **slot, u8 value)
{
  (*slot)->unk424 = value;
}
