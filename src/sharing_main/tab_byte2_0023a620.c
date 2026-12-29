/* HSTMATCH module=hstp_trans_main.prx start=0x0023a620 end=0x0023a6f8 symbol=FUN_0023a620 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the row is the shared type and the cell index comes from SideCell; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039aff4[], DAT_0039b0b0[], DAT_0039afa8[];
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, text, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

/* Entry col of array b on the selected side of a table row. */
u8 FUN_0023a620(int row, int col, int side)
{
    HST_ASSERT(row >= 0 && row <= 1024, DAT_0039aff4, 207);
    HST_ASSERT(col >= 0 && col < SIDE_COLS, DAT_0039b0b0, 208);
    if (side == SIDE_SECOND) {
        return DAT_003ea8e8->slots.rows[row].cell[SideCell(1, SIDE_ARRAY_B, col)];
    }
    return DAT_003ea8e8->slots.rows[row].cell[SideCell(0, SIDE_ARRAY_B, col)];
}
