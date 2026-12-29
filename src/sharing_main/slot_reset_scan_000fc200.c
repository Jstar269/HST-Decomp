/* HSTMATCH module=hstp_trans_main.prx start=0x000fc200 end=0x000fc270 symbol=FUN_000fc200 lang=c99 */
/* Clone of src/eboot/slot_reset_scan_000f6b0c.c (hstclone.py tag ds1018ar4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): walk 32 slots of 64 bytes and mark the table dirty, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

void FUN_000fc200(ResetSlotTable *base, int key)
{
    unsigned int i = 0;

    for (; i < 32; i++) {
        if (key != 0 && key != base->slots[i].key)
            continue;
        base->slots[i].unk00 = 0;
        base->slots[i].unk04 = -1;
        base->slots[i].unk08 = 0;
        base->slots[i].key = 0;
        base->slots[i].unk10 = -1;
        base->slots[i].unk20 = 0;
        base->slots[i].unk24 = 0;
        base->slots[i].unk28 = 0;
        base->slots[i].unk2c = 1.0f;
        base->slots[i].unk30 = 0;
        base->slots[i].unk34 = 0;
        base->slots[i].unk38 = 0;
    }
    base->dirty = 1;
}
