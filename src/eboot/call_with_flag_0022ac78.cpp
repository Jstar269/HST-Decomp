/* HSTMATCH module=EBOOT.BIN start=0x0022ac78 end=0x0022acf0 symbol=FUN_0022ac78 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1/v0c) corrected by an AI agent (Claude Code, claude-opus-5-6): the flag is the side of the shared side table, written as one condition; exact match verified; names and types await human review. */
#include "hst/side_table.h"

extern "C" SideStatus *FUN_0022cd60();
extern "C" void FUN_0022ad48(int row, int col, int side);

/* Passes a table cell on with the side that is selected at the moment, the first one when there is no status. */
extern "C" void FUN_0022ac78(int row, int col)
{
    bool second = FUN_0022cd60() != 0 && CurrentSide(FUN_0022cd60()) == SIDE_SECOND;
    FUN_0022ad48(row, col, second);
}
