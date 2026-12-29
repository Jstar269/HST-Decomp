/* HSTMATCH module=EBOOT.BIN start=0x0022c8d8 end=0x0022c928 symbol=FUN_0022c8d8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the flag byte is a member of the typed game record; exact match verified; names and types await human review. */
#include "hst/entry_flags.h"
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

/* Sets or clears flag C of the flag byte at `index`. */
void FUN_0022c8d8(int index, int enable)
{
    if (enable != 0) {
        GetSlots(DAT_003415a8)->slot_flags[index] |= ENTRY_FLAG_C;
    } else {
        GetSlots(DAT_003415a8)->slot_flags[index] &= ~ENTRY_FLAG_C;
    }
}
