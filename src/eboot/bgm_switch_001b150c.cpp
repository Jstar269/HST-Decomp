/* HSTMATCH module=EBOOT.BIN start=0x001b150c end=0x001b163c symbol=FUN_001b150c lang=c++ */
/* Reconstruction by an AI agent: port of bgm_switch_001bf504.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

extern "C" {
extern float DAT_002e515c[];
extern char DAT_0034179c[];
void FUN_00062904(void *, int);
int FUN_000627e8(void *, int);
unsigned char *FUN_0022cd60(void);
void FUN_001b210c(void *, int *, float, float);
}

static inline int HasSlot(SlotTable *o, int idx)
{
    int ok = idx < SLOT_COUNT;
    if (!ok)
        return ok;
    return o->slot[idx] != 0;
}

static inline int PlayBgm(SlotTable *self, int id)
{
    int cur = self->unk7b0;
    if (id != cur) {
        if (HasSlot(self, cur)) {
            if (self->unk7ac >= 0) {
                FUN_00062904(self->slot[cur], self->unk7ac);
                self->unk7ac = -1;
            }
            self->unk7b0 = SLOT_COUNT;
        }
        int ok = (id >= 0);
        if (ok) {
            ok = (id < 50);
        }
        if (ok && HasSlot(self, id)) {
            self->unk7b0 = id;
            self->unk7ac = FUN_000627e8(self->slot[id], 0);
            float vol = DAT_002e515c[(unsigned)id];
            FUN_001b210c(DAT_0034179c, &self->unk7ac, vol, vol);
        }
        return 1;
    }
    return 0;
}

extern "C" int FUN_001b150c(SlotTable *self)
{
    if (*FUN_0022cd60() == 0) {
        return 0;
    }
    return PlayBgm(self, self->court_sound + 14);
}
