/* HSTMATCH module=EBOOT.BIN start=0x0010cd24 end=0x0010cf4c symbol=FUN_0010cd24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mode_list.h"
#include "hst/pad_state.h"
#include "hst/slot_lookup.h"

struct Pulse_0010cd24 {
    ModeList *list;
    int unk04;
    int counter;
    int index;
    char pad10[0x68 - 0x10];
    int state;
    signed char unk6c;
    signed char unk6d;
};

enum {
    PULSE_INITIAL = 0,
    PULSE_ACTIVE = 1,
    PULSE_FINISHED = 2,
    PULSE_DURATION = 20,
    BUTTON_CROSS = 0x4000
};

extern "C" {
void FUN_0010bc70(ModeList *);
int FUN_001b1c44(SlotTable **, int);
void FUN_0010c69c(Pulse_0010cd24 *, int);
void FUN_0001dfe8(PadState *, int);
void FUN_0001e23c(PadState *, int, int);
extern SlotTable *DAT_0034179c;
extern PadState *DAT_002cfc8c;
extern int DAT_002d9218;
}

static inline int Pick(const int &setting, int span)
{
    return setting > 1 ? setting : (span <= 0 ? span : 1);
}

static inline bool IsCrossReleased(const PadBits &bits)
{
    return !bits.st2;
}

extern "C" void FUN_0010cd24(Pulse_0010cd24 *self)
{
    self->unk6c = 0;
    self->unk6d = 0;
    if (self->state != PULSE_ACTIVE) {
        FUN_0010bc70(self->list);
    }
    if (self->list->items[self->index]->flags & MODE_ITEM_LOCKED) {
        return;
    }
    if (self->list->unkea != 0) {
        FUN_001b1c44(&DAT_0034179c, 1);
    }
    if (self->state == PULSE_INITIAL) {
        if (self->list->unke8 != 0) {
            self->state = PULSE_ACTIVE;
            self->counter = 0;
            if (self->list->cur == 0) {
                self->unk6c = 1;
                FUN_001b1c44(&DAT_0034179c, 3);
            } else {
                self->unk6d = 1;
                FUN_001b1c44(&DAT_0034179c, 4);
            }
            ModeList *list = self->list;
            list->orient = 0;
            list->unk114 = 1;
        } else if (IsCrossReleased(DAT_002cfc8c->byte8b)) {
            self->state = PULSE_FINISHED;
            ModeList *list = self->list;
            int selection = Pick(DAT_002d9218, list->last - list->unke0);
            int previous = list->cur;
            if (previous != selection) {
                short oldKey = list->recs[previous].unk00;
                short newKey = list->recs[selection].unk00;
                list->unkd0 = oldKey != newKey ? 3 : 0;
                list->unkea = 1;
            }
            list->cur = selection;
            FUN_0001dfe8(DAT_002cfc8c, BUTTON_CROSS);
            FUN_0001e23c(DAT_002cfc8c, BUTTON_CROSS, 1);
            self->unk6d = 1;
            FUN_001b1c44(&DAT_0034179c, 4);
        }
    } else if (self->state == PULSE_ACTIVE) {
        if (self->counter >= PULSE_DURATION) {
            self->state = PULSE_FINISHED;
        }
    }
    FUN_0010c69c(self, self->list->cur);
}
