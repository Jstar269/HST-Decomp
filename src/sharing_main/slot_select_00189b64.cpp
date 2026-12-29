/* HSTMATCH module=hstp_trans_main.prx start=0x00189b64 end=0x00189c84 symbol=FUN_00189b64 lang=c++ */
/* Reconstruction by an AI agent: port of slot_select_0017d470.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the types of hst/slot_mgr.h in place of private ones, the state of an entry is an enum; exact match verified; names and types await human review. */
/* Makes `slot` the current one. A slot with values of its own in the table switches to state 1 at once; any other asks for
   state 3, and when it is in the same state as the slot before it, it takes over that slot's playing time. */
#include "hst/slot_mgr.h"

extern "C" void FUN_00095714(void *models, int which, float time);

enum { STATE_VALUES = 1, STATE_PLAIN = 3 };

/* How long the motion of an entry has been playing. */
static inline float PlayingTime(const SlotEntry *entry)
{
    return entry->body ? entry->body->time : 0.0f;
}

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
    int old = self->cur;

    self->cur = slot;
    do {
        ValueEntry *row = &self->table[i];
        if (row->id == slot) {
            if (row->vals.v[0] != VALUE_UNSET || row->vals.v[2] != VALUE_UNSET) {
                Enter(self, STATE_VALUES);
                found = true;
                break;
            }
        }
        i++;
    } while (i < VALUE_TABLE_SIZE);

    if (!found) {
        SlotEntry *entry = self->entries[slot];
        Request(self, STATE_PLAIN);
        if (slot != old) {
            SlotEntry *before = self->entries[old];
            SlotState state = before->state;
            if (entry->state == state)
                FUN_00095714(entry->sub, -1, PlayingTime(before));
        }
    }
}
