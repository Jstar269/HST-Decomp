/* HSTMATCH module=EBOOT.BIN start=0x0021b478 end=0x0021b5d0 symbol=FUN_0021b478 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"
#include "hst/ease_screen.h"

extern int DAT_003097a4;
extern int DAT_002f0160;
extern float DAT_002eff88;
extern int DAT_002f00b8[];
struct Entry;
extern Entry DAT_002f0100[];
extern int DAT_002f0154;
extern int DAT_002f0158;
extern int DAT_002f0190;
extern "C" void FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, void *, int);
extern "C" void FUN_00103540(void *, float);
extern "C" EaseSlot *FUN_001039d8(void *, int, int);
extern "C" PaneItem *FUN_001026b8(EaseSlot *, int);
extern "C" void FUN_000143b0(void *, void *, void *);
extern "C" void FUN_0021b79c(void *);

struct Entry {
    int idx;
    int id;
    int out;
};

extern "C" EaseScreen *FUN_0021b478(EaseScreen *self) {
    FUN_00102e38(self);
    self->vt = &DAT_003097a4;
    FUN_00104118(self, &DAT_002f0160, 0);
    FUN_00103540(self, DAT_002eff88);
    for (int i = 0; i < EASE_SLOT_COUNT; i++) {
        self->slots[i] = FUN_001039d8(self, DAT_002f00b8[i], 0);
    }
    for (int i = 0; i < EASE_OBJECT_COUNT; i++) {
        Entry *entry = &DAT_002f0100[i];
        int layer = entry->idx;
        PaneItem *object = FUN_001026b8(self->slots[layer], entry->id);
        self->objects[i] = (int)object;
        entry->out = object->unk24;
    }
    int index_a = DAT_002f0154;
    struct EaseTarget *target = (struct EaseTarget *)((PaneItem *)self->objects[index_a])->unk20;
    self->target = target;
    int index_b = DAT_002f0158;
    self->unk94 = ((PaneItem *)self->objects[index_b])->unk20;
    self->unk5c = 0;
    self->counter = EASE_COUNTER_IDLE;
    self->unk198 = 0;
    FUN_000143b0(self->buf, &DAT_002f0190, target);
    FUN_0021b79c(self);
    return self;
}
