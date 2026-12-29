/* HSTMATCH module=hstp_trans_main.prx start=0x001f8dac end=0x001f8dbc symbol=FUN_001f8dac lang=c99 */
/* Clone of src/eboot/FUN_001eab08.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): read the referenced PaneOwner member; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct PaneOwner {
    char pad00[0x3e4];
    int unk3e4;
} PaneOwner;

bool FUN_001f8dac(PaneOwner **ref)
{
  return (*ref)->unk3e4 != 0;
}
