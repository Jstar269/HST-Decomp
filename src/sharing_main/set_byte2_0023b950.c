/* HSTMATCH module=hstp_trans_main.prx start=0x0023b950 end=0x0023b9b0 symbol=FUN_0023b950 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039b178[], DAT_0039afa8[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, DAT_0039b178, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

/* Stores one entry of the record's second byte table. */
void FUN_0023b950(int index, char value)
{
    HST_ASSERT(index >= 0 && index < 256, 427);
    GetSlots(DAT_003ea8e8)->unk8c00[index] = value;
}
