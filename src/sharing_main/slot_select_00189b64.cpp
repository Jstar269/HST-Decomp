/* HSTMATCH module=hstp_trans_main.prx start=0x00189b64 end=0x00189c84 symbol=FUN_00189b64 lang=c++ */
/* Reconstruction by an AI agent: port of slot_select_0017d470.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/slot_select_0017d470.cpp. */
/* Makes `slot` the current one. A slot with values of its own in the table switches to state 1 at once; any other asks for
   state 3, and when it shows the same model as the slot before it, it takes over that slot's playing time. */
#include "hst/slot_mgr.h"

extern "C" void FUN_00095714(void *models, int which, float time);

enum { SLOTS = 10, STATE_VALUES = 1, STATE_PLAIN = 3 };

/* One row of the value table. */
struct SlotValues {
    int slot;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int pad14[3];
};

/* The slot manager with its value table. */
struct SlotTable {
    char pad00[0x5c];
    SlotValues values[SLOTS];
};

struct Playing {
    char pad00[0x108];
    float time;
};

/* A slot entry with the model it shows. */
struct ModelSlot {
    int model;
    int unk04[3];
    char models[0x58];
    Playing *playing;

    float Time() const { return playing ? playing->time : 0.0f; }
};

/* Asks for a state; the next update takes it over. */
static inline void Request(SlotMgr *self, int state)
{
    if (self->unk50 != state)
        self->unk54 = state;
    else if (self->unk54 != 0)
        self->unk54 = 0;
}

/* Goes to a state at once. */
static inline void Enter(SlotMgr *self, int state)
{
    if (self->unk50 != state) {
        self->unk54 = state;
        if (self->unk54 != 0) {
            self->unk50 = self->unk54;
            self->unk54 = 0;
        }
    } else if (self->unk54 != 0)
        self->unk54 = 0;
}

extern "C" void FUN_00189b64(SlotMgr *self, int slot)
{
    bool found = false;
    int i = 0;
    int old = self->cur;    /* the slot before, later the model it shows */

    self->cur = slot;
    do {
        SlotValues *row = &((SlotTable *)self)->values[i];
        if (row->slot == slot) {
            if (row->unk08 != VALUE_UNSET || row->unk10 != VALUE_UNSET) {
                Enter(self, STATE_VALUES);
                found = true;
                break;
            }
        }
        i++;
    } while (i < SLOTS);

    if (!found) {
        ModelSlot *entry = (ModelSlot *)self->entries[slot];
        Request(self, STATE_PLAIN);
        if (slot != old) {
            ModelSlot *before = (ModelSlot *)self->entries[old];
            old = before->model;
            if (entry->model == old)
                FUN_00095714(entry->models, -1, before->Time());
        }
    }
}
