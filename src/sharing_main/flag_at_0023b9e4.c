/* HSTMATCH module=hstp_trans_main.prx start=0x0023b9e4 end=0x0023ba04 symbol=FUN_0023b9e4 lang=c99 */
/* Clone of src/eboot/flag_at_0022bf74.c (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the byte is an element of the typed game record; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003ea8e8;

/* Nonzero when byte `index` of the record's second byte table is set. */
int FUN_0023b9e4(int index)
{
    return GetSlots(DAT_003ea8e8)->unk8c00[index] != 0;
}
