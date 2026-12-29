/* HSTMATCH module=hstp_trans_main.prx start=0x002424e0 end=0x00242658 symbol=FUN_002424e0 lang=c++ */
/* Clone of src/eboot/slot_refresh_002323e0.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the two reasons to skip a slot are collected in one flag; exact match verified; names and types await human review. */
#include "hst/game_record.h"

/* Per-slot state refresh over ten slots: four int[10] tables at +0x200/+0x228/+0x250/+0x278; the slot
   flag bytes live in the game record (the same bytes the predicates FUN_0023c3cc (bit 0),
   FUN_0023c5e0 (bit 1), FUN_0023c4c8 (bit 2) test). Names provisional. */
extern GameRecord *DAT_003ea8e8;
extern int DAT_0039bf2c;
extern "C" int FUN_0023c4c8(int);
extern "C" int FUN_0023c5e0(int);
extern "C" int FUN_0023c3cc(int);
extern "C" int FUN_0023bca8(int);

struct Slots {
    char pad[0x200];
    int status[RECORD_SLOT_COUNT];
    int unk228[RECORD_SLOT_COUNT];
    int unk250[RECORD_SLOT_COUNT];
    int unk278[RECORD_SLOT_COUNT];
};

extern "C" void FUN_002424e0(Slots *self) {
    RecordSlots *save = &DAT_003ea8e8->slots;
    for (int i = 0; i < RECORD_SLOT_COUNT; i++) {
        self->unk228[i] = 0;
        bool skip = false;
        skip |= i == DAT_0039bf2c - 1;
        skip |= i == 8 && FUN_0023c4c8(7) && !FUN_0023c5e0(8);
        if (!FUN_0023c3cc(i) || skip) {
            self->status[i] = 0;
        } else if (!FUN_0023bca8(i)) {
            self->status[i] = 1;
        } else if (!FUN_0023c5e0(i)) {
            self->status[i] = 2;
        } else if (self->unk228[i] < 100) {
            self->status[i] = 3;
        } else {
            self->status[i] = 5;
        }
        bool clear = !(save->slot_flags[i] & SLOT_FLAG_BIT7);
        if (i != 0 && self->status[i] == 2 && clear) {
            self->status[i] = 4;
        }
        self->unk250[i] = 0;
        self->unk278[i] = 0;
    }
}
