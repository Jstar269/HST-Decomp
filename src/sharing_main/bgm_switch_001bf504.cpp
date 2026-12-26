/* HSTMATCH module=hstp_trans_main.prx start=0x001bf504 end=0x001bf660 symbol=FUN_001bf504 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

extern "C" {
extern float DAT_0038ca8c[];
extern char DAT_003eaad8[];
extern const char DAT_00390e3c[];
extern const char DAT_00390e78[];
extern const char DAT_003912c0[];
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
    HST_ASSERT(res < SLOT_COUNT, DAT_003912c0, 3515);
    return DAT_0038ca8c[res];
}

extern "C" int FUN_001bf504(SlotTable *self, int id)
{
    int cur = self->unk7b8;
    if (id != cur) {
        if (HasSlot(self, cur)) {
            if (self->unk7b4 >= 0) {
                FUN_000637c8(self->slot[cur], self->unk7b4);
                self->unk7b4 = -1;
            }
            self->unk7b8 = SLOT_COUNT;
        }
        if (*FUN_0023ce60() != 0) {
            int ok = (id >= 0);
            if (ok) {
                ok = (id < 50);
            }
            if (ok && HasSlot(self, id)) {
                self->unk7b8 = id;
                self->unk7b4 = FUN_000636ac(self->slot[id], 0);
                float vol = GetVolume((unsigned)id);
                FUN_001c01a0(DAT_003eaad8, &self->unk7b4, vol, vol);
            }
        }
        return 1;
    }
    return 0;
}
