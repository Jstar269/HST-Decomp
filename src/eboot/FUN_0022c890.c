/* HSTMATCH module=EBOOT.BIN start=0x0022c890 end=0x0022c8b4 symbol=FUN_0022c890 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Claude Code, claude-opus-5-6): the flag byte is a member of the typed game record; exact match verified; names and types await human review. */
#include "hst/entry_flags.h"
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

/* Sets flag A of the flag byte at `index`. */
void FUN_0022c890(int index)
{
    GetSlots(DAT_003415a8)->slot_flags[index] |= ENTRY_FLAG_A;
}
