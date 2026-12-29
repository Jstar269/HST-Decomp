/* HSTMATCH module=EBOOT.BIN start=0x000dbc54 end=0x000dbc90 symbol=FUN_000dbc54 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): check the two signed codes in the first team slot; exact match verified; names and types await human review. */
#include "hst/slot_block.h"

extern TeamSlot DAT_003417b8[];

int FUN_000dbc54(void *self, int ch)
{
    TeamSlot *base = DAT_003417b8;
    unsigned i;
    signed char c;
    for (i = 0; i < 2; i++) {
        c = base->unk00[i + 9];
        if (c == ch)
            return 1;
    }
    return 0;
}
