/* HSTMATCH module=EBOOT.BIN start=0x001b3ce8 end=0x001b3e2c symbol=FUN_001b3ce8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

struct SlotOwner {
    SlotTable *table;
};

extern "C" {
extern float DAT_002e515c[]; /* volume per slot */
void FUN_00062904(void *, int);
int FUN_000627e8(void *, int);
int FUN_00062a6c(int);
void FUN_00062a9c(int, int, int);
}

static inline int HasSlot(SlotTable *t, int idx)
{
    int ok = idx < SLOT_COUNT;
    if (!ok) {
        return ok;
    }
    return t->slot[idx] != 0;
}

static inline float SlotVolume(unsigned slot)
{
    return DAT_002e515c[slot];
}

static inline int CurrentTrack(const SlotTable *t)
{
    return t->unk7b0;
}

static inline int StartedOk(int *handle)
{
    if (*handle < 0 || FUN_00062a6c(*handle) == 0) {
        *handle = -1;
        return 0;
    }
    return 1;
}

/* Stops the current track and starts track `id`. */
extern "C" void FUN_001b3ce8(SlotOwner *self, int id)
{
    SlotTable *t = self->table;
    if (HasSlot(t, t->unk7b0)) {
        if (t->unk7ac >= 0) {
            FUN_00062904(t->slot[CurrentTrack(t)], t->unk7ac);
            t->unk7ac = -1;
        }
        t->unk7b0 = SLOT_COUNT;
    }
    int ok = id >= 0;
    if (ok) {
        ok = id < 50;
    }
    if (ok && HasSlot(t, id)) {
        t->unk7b0 = id;
        t->unk7ac = FUN_000627e8(t->slot[id], 0);
        float vol = SlotVolume(id);
        if (StartedOk(&t->unk7ac)) {
            int level = (int)(128.0f * vol);
            FUN_00062a9c(t->unk7ac, level, level);
        }
    }
}
