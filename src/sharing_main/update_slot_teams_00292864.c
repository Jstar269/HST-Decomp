/* HSTMATCH module=hstp_trans_main.prx start=0x00292864 end=0x002929dc symbol=FUN_00292864 lang=c99 */
/* Clone of src/eboot/update_slot_teams_0028144c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

#include "hst/slot_block.h"

extern SetupData *DAT_003ea8e8;
extern unsigned char DAT_003eaaf6;
extern int DAT_003f3aac;
extern int FUN_0025df78(int, float);

/* Looks up the setup-table float for a slot id (0.0f when the flag byte is set) and converts it through FUN_0025df78. */
static inline int GetSlotVal(short id) {
    SetupData *setup = DAT_003ea8e8;
    SetupTable *table = &setup->table;
    SetupEntry *e;
    if (id >= 0) {
        if (id < SETUP_ENTRY_COUNT) {
            e = &table->entries[id];
        } else {
            e = 0;
        }
    } else {
        e = 0;
    }
    float f = e->f4;
    if (DAT_003eaaf6 != 0) {
        f = 0.0f;
    }
    return FUN_0025df78(DAT_003f3aac, f);
}

/* Assigns the team byte of each of the three slots according to the mode. */
void FUN_00292864(SlotBlockOwner *self) {
    int team0 = GetSlotVal(self->block.slots[0].id);
    int team1 = 0;
    if (self->unk5c == 1) {
        if (self->mode != 3 && self->mode != 0) {
            team1 = GetSlotVal(self->block.slots[1].id);
        }
    }
    switch (self->mode) {
    case 3:
        self->block.slots[0].team = team0;
        self->block.slots[1].team = 9;
        self->block.slots[2].team = 9;
        break;
    case 2:
        self->block.slots[0].team = team0;
        self->block.slots[1].team = team1;
        self->block.slots[2].team = team1;
        break;
    case 1:
    case 0:
        self->block.slots[0].team = team0;
        self->block.slots[1].team = team1;
        self->block.slots[2].team = team1;
        break;
    }
}
