/* HSTMATCH module=hstp_trans_main.prx start=0x0023a4d4 end=0x0023a54c symbol=FUN_0023a4d4 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1/v0c) corrected by an AI agent (Claude Code, claude-opus-5-6): the flag is the side of the shared side table, written as one condition; exact match verified; names and types await human review. */
#include "hst/side_table.h"

extern "C" SideStatus *FUN_0023ce60();
extern "C" void FUN_0023a620(int row, int col, int side);

/* Passes a table cell on with the side that is selected at the moment, the first one when there is no status. */
extern "C" void FUN_0023a4d4(int row, int col)
{
    bool second = FUN_0023ce60() != 0 && CurrentSide(FUN_0023ce60()) == SIDE_SECOND;
    FUN_0023a620(row, col, second);
}
