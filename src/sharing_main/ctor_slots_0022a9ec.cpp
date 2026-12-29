/* HSTMATCH module=hstp_trans_main.prx start=0x0022a9ec end=0x0022ab44 symbol=FUN_0022a9ec lang=c++ */
/* Clone of src/eboot/ctor_slots_0021b478.cpp (hstclone.py tag ds1011s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"
#include "hst/ease_screen.h"

extern int DAT_003b2a70;
extern int DAT_0039852c;
extern float DAT_00398354;
extern int DAT_00398484[];
struct Entry;
extern Entry DAT_003984cc[];
extern int DAT_00398520;
extern int DAT_00398524;
extern int DAT_0039855c;
extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" EaseSlot *FUN_00109304(void *, int, int);
extern "C" PaneItem *FUN_00108124(EaseSlot *, int);
extern "C" void FUN_000143b0(void *, void *, void *);
extern "C" void FUN_0022ad10(void *);

struct Entry {
    int idx;
    int id;
    int out;
};

extern "C" EaseScreen *FUN_0022a9ec(EaseScreen *self) {
    FUN_0010873c(self);
    self->vt = &DAT_003b2a70;
    FUN_00109a44(self, &DAT_0039852c, 0);
    FUN_00108e6c(self, DAT_00398354);
    for (int i = 0; i < EASE_SLOT_COUNT; i++) {
        self->slots[i] = FUN_00109304(self, DAT_00398484[i], 0);
    }
    for (int i = 0; i < EASE_OBJECT_COUNT; i++) {
        Entry *entry = &DAT_003984cc[i];
        int layer = entry->idx;
        PaneItem *object = FUN_00108124(self->slots[layer], entry->id);
        self->objects[i] = (int)object;
        entry->out = object->unk24;
    }
    int index_a = DAT_00398520;
    struct EaseTarget *target = (struct EaseTarget *)((PaneItem *)self->objects[index_a])->unk20;
    self->target = target;
    int index_b = DAT_00398524;
    self->unk94 = ((PaneItem *)self->objects[index_b])->unk20;
    self->unk5c = 0;
    self->counter = EASE_COUNTER_IDLE;
    self->unk198 = 0;
    FUN_000143b0(self->buf, &DAT_0039855c, target);
    FUN_0022ad10(self);
    return self;
}
