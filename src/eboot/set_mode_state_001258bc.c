/* HSTMATCH module=EBOOT.BIN start=0x001258bc end=0x00125c4c symbol=FUN_001258bc lang=c99 */
/* Reconstruction by an AI agent (external matching lane), corrected by AI agents, last by Claude Code (claude-opus-5-6): every field is read from the typed row of the state table; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/actor_state.h"

/* State ids from STATE_GROUP_FIRST up to (not including) STATE_GROUP_END start the actor with its unk90 timing. */
#define STATE_GROUP_FIRST 0x80
#define STATE_GROUP_END 0xc0

extern int DAT_002da1f4;        /* lower limit for the timing value */
extern StateRow DAT_0033b584[]; /* state table */
extern u32 DAT_00340284;        /* host object */
extern void FUN_00124bf8(ActorState *self, int slot, StateRow *row);
extern int FUN_001252fc();
extern void FUN_00125c4c(float param_1, ActorState *self);
extern void FUN_0013096c();
extern void FUN_00130b3c();
extern int FUN_00131a78();
extern u8 *FUN_00132124();

/* Switches the actor to a new state: resets its timers, picks the state row (or a blend between two rows) and starts it. */
void FUN_001258bc(ActorState *self, int new_state)
{
    int extra;
    float length;
    int rest;

    if (new_state == self->stateIdx)
        return;
    self->stateIdx = new_state;
    self->unk5c = 0;
    FUN_00125c4c(0.0f, self);
    if (self->stateIdx >= STATE_GROUP_FIRST && self->stateIdx < STATE_GROUP_END) {
        int *timing;
        if (self->unk90 < DAT_002da1f4)
            timing = &DAT_002da1f4;
        else
            timing = &self->unk90;
        self->unk64 = (float)*timing;
    } else {
        self->unk64 = 0;
    }

    if (DAT_0033b584[self->stateIdx].unk50 == 7)
        FUN_0013096c(DAT_00340284, 1);
    else
        FUN_0013096c(DAT_00340284, 0);

    extra = FUN_00131a78(DAT_00340284, DAT_0033b584[self->stateIdx].unk4f);
    length = DAT_0033b584[self->stateIdx].unk1c;
    rest = (int)(length + extra - self->unk90);
    if (DAT_0033b584[self->stateIdx].unk50 == 6) {
        self->unk6c = (float)rest;
        self->unk70 = (float)rest;
    } else {
        self->unk6c = -1.0f;
    }

    if (DAT_0033b584[self->stateIdx].unk4e == 0) {
        StateRow *row;
        self->unk84 = -1.0f;
        self->unk88 = 0;
        row = &DAT_0033b584[self->stateIdx];
        self->slots[0] = row;
        FUN_00124bf8(self, 0, row);
    } else {
        short link = DAT_0033b584[self->stateIdx].unk46;
        int found;
        int next;
        FUN_00132124(link, &found);
        next = FUN_001252fc(self, found);
        if (rest > 0) {
            StateRow *row = &DAT_0033b584[self->stateIdx];
            self->slots[0] = 0;
            FUN_00124bf8(self, 1, row);
            FUN_00124bf8(self, 2, &DAT_0033b584[next]);
            self->unk84 = 0;
            self->unk88 = (float)rest;
            if (DAT_0033b584[self->stateIdx].unk50 == 7)
                FUN_00130b3c(DAT_00340284, rest);
        } else if (self->unk94 == 0 && (self->stateIdx == 4 || self->stateIdx == 7 || link == 60)) {
            StateRow *row;
            self->unk84 = -1.0f;
            self->unk88 = 0;
            row = &DAT_0033b584[self->stateIdx];
            self->slots[0] = row;
            FUN_00124bf8(self, 0, row);
        } else {
            FUN_001258bc(self, next);
        }
    }
}
