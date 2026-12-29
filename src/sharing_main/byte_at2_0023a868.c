/* HSTMATCH module=hstp_trans_main.prx start=0x0023a868 end=0x0023a8c8 symbol=FUN_0023a868 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039b104[], DAT_0039afa8[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, DAT_0039b104, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

/* One entry of the record's first byte table. */
u8 FUN_0023a868(int index)
{
    HST_ASSERT(index >= 0 && index < 1024, 244);
    return GetSlots(DAT_003ea8e8)->unk8800[index];
}
