/* HSTMATCH module=EBOOT.BIN start=0x0022acf0 end=0x0022ad48 symbol=FUN_0022acf0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): cells of the row by SideCell in place of byte offsets; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/side_table.h"

extern SideTable *DAT_003415a8;

/* Returns entry col of array a on the selected side of a table row. */
u8 FUN_0022acf0(int row,int col,int side)
{
  if (side == SIDE_SECOND) {
    return DAT_003415a8->rows[row].cell[SideCell(SIDE_SECOND, SIDE_ARRAY_A, col)];
  }
  return DAT_003415a8->rows[row].cell[SideCell(SIDE_FIRST, SIDE_ARRAY_A, col)];
}
