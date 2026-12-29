/* HSTMATCH module=hstp_trans_main.prx start=0x0023a7cc end=0x0023a868 symbol=FUN_0023a7cc lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039b104[], DAT_0039b02c[], DAT_0039afa8[];
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, text, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

/* Stores a value of 0 to 6 in the record's first byte table. */
void FUN_0023a7cc(int index, int value)
{
    HST_ASSERT(index >= 0 && index < 1024, DAT_0039b104, 237);
    HST_ASSERT(value >= 0 && value < 7, DAT_0039b02c, 238);
    GetSlots(DAT_003ea8e8)->unk8800[index] = value;
}
