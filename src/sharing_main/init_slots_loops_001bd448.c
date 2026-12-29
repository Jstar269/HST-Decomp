/* HSTMATCH module=hstp_trans_main.prx start=0x001bd448 end=0x001bd4e4 symbol=FUN_001bd448 lang=c99 */
/* Clone of src/eboot/init_slots_loops_001afd70.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: loop bounds written inclusive (i <= 0x31 etc.) to get slti at; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

extern void FUN_001bde64(SlotTable *self, int slot);

void FUN_001bd448(SlotTable *self)
{
    int i; /* slot id */
    i = 0x28;
    do {
        FUN_001bde64(self, i);
        i = i + 1;
    } while (i <= 0x31);
    i = 0x84;
    do {
        FUN_001bde64(self, i);
        i = i + 1;
    } while (i <= 0x97);
    i = 0x98;
    do {
        FUN_001bde64(self, i);
        i = i + 1;
    } while (i <= 0xab);
    self->unk7a4 = -1;
    self->unk7c4 = -1;
    self->unk7c8 = SLOT_COUNT;
}
