/* HSTMATCH module=hstp_trans_main.prx start=0x0023c7b0 end=0x0023c838 symbol=FUN_0023c7b0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the record is a member of the typed table and the test names both values; exact match verified; names and types await human review. */
#include "hst/record_table.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039b1bc[], DAT_0039afa8[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, DAT_0039b1bc, DAT_0039afa8, line); for (;;) {} } } while (0)
extern FlagLookup *DAT_003eb004;

/* The kind 0 record at index, 0 when there is none. */
static inline SubRec *GetSub(FlagLookup *table, int index)
{
    if (index >= 0 && index < 15) {
        return &table->subs[index];
    }
    return 0;
}

/* Nonzero when the first byte of kind 0 record `index` is 4 or 5. */
int FUN_0023c7b0(int index)
{
    HST_ASSERT(index >= 0 && index < 15, 809);
    SubRec *sub = GetSub(DAT_003eb004, index);
    if (sub->a == 4 || sub->a == 5) {
        return 1;
    }
    return 0;
}
