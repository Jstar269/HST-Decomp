/* HSTMATCH module=EBOOT.BIN start=0x0022bf74 end=0x0022bf94 symbol=FUN_0022bf74 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

/* Nonzero when byte `index` of the record's second byte table is set. */
int FUN_0022bf74(int index)
{
    return GetSlots(DAT_003415a8)->unk8c00[index] != 0;
}
