/* HSTMATCH module=hstp_trans_main.prx start=0x001bf258 end=0x001bf3b8 symbol=FUN_001bf258 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

extern "C" {
extern float DAT_0038ca8c[];
extern char DAT_003eaad8[];
extern const char DAT_00390e3c[];
extern const char DAT_003912c0[];
extern const char DAT_00390e78[];
void FUN_000637c8(void *, int);
int FUN_000636ac(void *, int);
unsigned char *FUN_0023ce60(void);
void FUN_001c01a0(void *, int *, float, float);
void FUN_001bd5cc(const char *, ...);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, txt, DAT_00390e78, line); for (;;) {} } } while (0)

static inline int HasSlot(SlotTable *o, int idx)
{
    int ok = idx < SLOT_COUNT;
    if (!ok)
        return ok;
    return o->slot[idx] != 0;
}

static inline float GetVolume(unsigned res)
{
    HST_ASSERT(res < SLOT_COUNT, DAT_003912c0, 3405);
    return DAT_0038ca8c[res];
}

static inline int PlayBgm(SlotTable *self, int id)
{
    int cur = self->unk7b0;
    if (id != cur) {
        if (HasSlot(self, cur)) {
            if (self->unk7ac >= 0) {
                FUN_000637c8(self->slot[cur], self->unk7ac);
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
            self->unk7ac = FUN_000636ac(self->slot[id], 0);
            float vol = GetVolume((unsigned)id);
            FUN_001c01a0(DAT_003eaad8, &self->unk7ac, vol, vol);
        }
        return 1;
    }
    return 0;
}

extern "C" int FUN_001bf258(SlotTable *self)
{
    if (*FUN_0023ce60() == 0) {
        return 0;
    }
    return PlayBgm(self, self->court_sound + 14);
}
