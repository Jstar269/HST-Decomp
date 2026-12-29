/* HSTMATCH module=hstp_trans_main.prx start=0x0023a058 end=0x0023a198 symbol=FUN_0023a058 lang=c99 */
/* Reconstruction by an AI agent (external matching lane), corrected by an AI agent (Claude Code, claude-opus-5-6): the cells are read from the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003ea8e8;
extern SideStatus *FUN_0023ce60(void);

/* The slot part of the current record. The sources that write GetSlots(DAT_003ea8e8) match with it as well. */
static inline RecordSlots *CurrentSlots(void)
{
    return &DAT_003ea8e8->slots;
}

/* Returns 1 when, at column col of a row, the second side's a entry is set while the first side's is clear, or
   when the entries compare in the wanted order (first branch: first side's b entry below the second side's; other
   branch: first side's a entry below 4 while the second side's is 4 or more). */
int FUN_0023a058(int row, int col)
{
    int result = 0;
    if (FUN_0023ce60() != 0 && FUN_0023ce60()->unk138 == 0) {
        if (CurrentSlots()->rows[row].cell[SideCell(SIDE_SECOND, SIDE_ARRAY_A, col)] > 0
            && CurrentSlots()->rows[row].cell[SideCell(SIDE_FIRST, SIDE_ARRAY_A, col)] == 0) {
            result = 1;
        } else if (CurrentSlots()->rows[row].cell[SideCell(SIDE_FIRST, SIDE_ARRAY_B, col)]
                   < CurrentSlots()->rows[row].cell[SideCell(SIDE_SECOND, SIDE_ARRAY_B, col)]) {
            result = 1;
        }
    } else {
        u8 second = CurrentSlots()->rows[row].cell[SideCell(SIDE_SECOND, SIDE_ARRAY_A, col)];
        if (second > 0 && CurrentSlots()->rows[row].cell[SideCell(SIDE_FIRST, SIDE_ARRAY_A, col)] == 0) {
            result = 1;
        } else if (CurrentSlots()->rows[row].cell[SideCell(SIDE_FIRST, SIDE_ARRAY_A, col)] < 4 && second >= 4) {
            result = 1;
        }
    }
    return result;
}
