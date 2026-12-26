/* HSTMATCH module=EBOOT.BIN start=0x001b2af0 end=0x001b2bb8 symbol=FUN_001b2af0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

struct SlotHolder_001b2af0 {
    SlotTable *table;
};

extern "C" {
extern float DAT_002e515c[];
int FUN_000627e8(void *, int);
int FUN_00062a6c(int);
void FUN_00062a9c(int, int, int);
}

static inline int HasSlot(SlotTable *o, int idx)
{
    int ok = idx < SLOT_COUNT;
    if (!ok)
        return ok;
    return o->slot[idx] != 0;
}

static inline int PlaySlot(SlotTable *o, int idx)
{
    int handle;
    if (!HasSlot(o, idx)) {
        handle = -1;
        return handle;
    }
    handle = FUN_000627e8(o->slot[idx], 0);
    float vol = DAT_002e515c[idx];
    int ok;
    if (handle < 0 || FUN_00062a6c(handle) == 0) {
        handle = -1;
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        int iv = (int)(vol * 128.0f);
        FUN_00062a9c(handle, iv, iv);
    }
    return handle;
}

extern "C" int FUN_001b2af0(SlotHolder_001b2af0 *holder, int index)
{
    SlotTable *o = holder->table;
    int idx = index + 50;
    return PlaySlot(o, idx);
}
