/* HSTMATCH module=EBOOT.BIN start=0x0022cb04 end=0x0022cb40 symbol=FUN_0022cb04 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

/* Stores one entry of the per-slot 8 by 8 table. */
void FUN_0022cb04(int slot, int group, int row, int col, s8 value)
{
    GetSlots(DAT_003415a8)->lobbyGimmickStat[slot][group][row][col] = value;
}
