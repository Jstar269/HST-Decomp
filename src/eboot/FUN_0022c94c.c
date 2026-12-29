/* HSTMATCH module=EBOOT.BIN start=0x0022c94c end=0x0022c988 symbol=FUN_0022c94c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Claude Code, claude-opus-5-6): the flag byte is a member of the typed game record; exact match verified; names and types await human review. */
#include "hst/entry_flags.h"
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

/* Sets flags B and C of the flag byte at `index`. */
void FUN_0022c94c(int index)
{
    GetSlots(DAT_003415a8)->slot_flags[index] |= ENTRY_FLAG_B;
    GetSlots(DAT_003415a8)->slot_flags[index] |= ENTRY_FLAG_C;
}
