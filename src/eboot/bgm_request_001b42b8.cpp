/* HSTMATCH module=EBOOT.BIN start=0x001b42b8 end=0x001b4418 symbol=FUN_001b42b8 lang=c++ */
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
unsigned char *FUN_0022cd60(void);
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

static inline int StartedOk(int *handle)
{
    if (*handle < 0 || FUN_00062a6c(*handle) == 0) {
        *handle = -1;
        return 0;
    }
    return 1;
}

/* Requests background music `id`: stops the current one and, when music is on, starts the new one. */
extern "C" int FUN_001b42b8(SlotOwner *self, int id)
{
    SlotTable *t = self->table;
    int cur = t->unk7b8;
    if (id != cur) {
        if (HasSlot(t, cur)) {
            if (t->unk7b4 >= 0) {
                FUN_00062904(t->slot[cur], t->unk7b4);
                t->unk7b4 = -1;
            }
            t->unk7b8 = SLOT_COUNT;
        }
        if (*FUN_0022cd60() != 0) {
            int ok = id >= 0;
            if (ok) {
                ok = id < 50;
            }
            if (ok && HasSlot(t, id)) {
                t->unk7b8 = id;
                t->unk7b4 = FUN_000627e8(t->slot[id], 0);
                float vol = SlotVolume(id);
                if (StartedOk(&t->unk7b4)) {
                    int level = (int)(128.0f * vol);
                    FUN_00062a9c(t->unk7b4, level, level);
                }
            }
        }
        return 1;
    }
    return 0;
}
