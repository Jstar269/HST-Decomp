/* HSTMATCH module=hstp_trans_main.prx start=0x0023c434 end=0x0023c4c8 symbol=FUN_0023c434 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the flag byte is a member of the typed game record; exact match verified; names and types await human review. */
#include "hst/entry_flags.h"
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039b2c4[], DAT_0039afa8[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, DAT_0039b2c4, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

/* Sets or clears flag C of the flag byte at `index`. */
void FUN_0023c434(int index, int enable)
{
    HST_ASSERT(index >= 0 && index < sizeof(DAT_003ea8e8->slots.slot_flags), 30);
    if (enable) {
        GetSlots(DAT_003ea8e8)->slot_flags[index] |= ENTRY_FLAG_C;
    } else {
        GetSlots(DAT_003ea8e8)->slot_flags[index] &= ~ENTRY_FLAG_C;
    }
}
