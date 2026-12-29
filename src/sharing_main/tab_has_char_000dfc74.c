/* HSTMATCH module=hstp_trans_main.prx start=0x000dfc74 end=0x000dfcb0 symbol=FUN_000dfc74 lang=c99 */
/* Clone of src/eboot/tab_has_char_000dbc54.c (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): check the two signed codes in the first team slot; exact match verified; names and types await human review. */
#include "hst/slot_block.h"

extern TeamSlot DAT_003eaaf0[];

int FUN_000dfc74(void *self, int ch)
{
    TeamSlot *base = DAT_003eaaf0;
    unsigned i;
    signed char c;
    for (i = 0; i < 2; i++) {
        c = base->unk00[i + 9];
        if (c == ch)
            return 1;
    }
    return 0;
}
