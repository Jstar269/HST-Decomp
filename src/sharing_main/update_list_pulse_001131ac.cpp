/* HSTMATCH module=hstp_trans_main.prx start=0x001131ac end=0x0011340c symbol=FUN_001131ac lang=c++ */
/* Reconstruction by an AI agent: port of update_list_pulse_0010cd24.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/mode_list.h"
#include "hst/pad_state.h"
#include "hst/slot_lookup.h"

struct PulseObj {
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
void FUN_00111f00(ModeList *);
void FUN_00110f4c(const char *, ...);
int FUN_001bfc3c(SlotTable **, int);
void FUN_00112a80(PulseObj *, int);
void FUN_0001dc34(PadState *, int);
void FUN_0001de88(PadState *, int, int);
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
extern SlotTable *DAT_003eaad8;
extern PadState *DAT_003751d4;
extern int DAT_0037ffec;
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, txt, DAT_002d1344, line); for (;;) {} } } while (0)

static inline ModeItem *ItemAt(ModeList *list, int idx)
{
    HST_ASSERT(idx >= 0 && idx < list->item_count, DAT_002d1350, 1014);
    return list->items[idx];
}

static inline int Pick(const int &setting, int span)
{
    return setting > 1 ? setting : (span <= 0 ? span : 1);
}

static inline bool IsCrossReleased(const PadBits &bits)
{
    return !bits.st2;
}

extern "C" void FUN_001131ac(PulseObj *self)
{
    self->unk6c = 0;
    self->unk6d = 0;
    if (self->state != PULSE_ACTIVE) {
        FUN_00111f00(self->list);
    }
    if (ItemAt(self->list, self->index)->flags & MODE_ITEM_LOCKED) {
        return;
    }
    if (self->list->unkea != 0) {
        FUN_001bfc3c(&DAT_003eaad8, 1);
    }
    if (self->state == PULSE_INITIAL) {
        if (self->list->unke8 != 0) {
            self->state = PULSE_ACTIVE;
            self->counter = 0;
            if (self->list->cur == 0) {
                self->unk6c = 1;
                FUN_001bfc3c(&DAT_003eaad8, 3);
            } else {
                self->unk6d = 1;
                FUN_001bfc3c(&DAT_003eaad8, 4);
            }
            ModeList *list = self->list;
            list->orient = 0;
            list->unk114 = 1;
        } else if (IsCrossReleased(DAT_003751d4->byte8b)) {
            self->state = PULSE_FINISHED;
            ModeList *list = self->list;
            int selection = Pick(DAT_0037ffec, list->last - list->unke0);
            int previous = list->cur;
            if (previous != selection) {
                short oldKey = list->recs[previous].unk00;
                short newKey = list->recs[selection].unk00;
                list->unkd0 = oldKey != newKey ? 3 : 0;
                list->unkea = 1;
            }
            list->cur = selection;
            FUN_0001dc34(DAT_003751d4, BUTTON_CROSS);
            FUN_0001de88(DAT_003751d4, BUTTON_CROSS, 1);
            self->unk6d = 1;
            FUN_001bfc3c(&DAT_003eaad8, 4);
        }
    } else if (self->state == PULSE_ACTIVE) {
        if (self->counter >= PULSE_DURATION) {
            self->state = PULSE_FINISHED;
        }
    }
    FUN_00112a80(self, self->list->cur);
}
