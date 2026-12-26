/* HSTMATCH module=hstp_trans_main.prx start=0x001c1f44 end=0x001c20b8 symbol=FUN_001c1f44 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

struct SlotOwner {
    SlotTable *table;
};

extern "C" {
extern float DAT_0038ca8c[];
extern const char DAT_00390e3c[];
extern const char DAT_003912c0[];
extern const char DAT_00390e78[];
void FUN_000637c8(void *, int);
int FUN_000636ac(void *, int);
int FUN_00063930(int);
void FUN_00063960(int, int, int);
void FUN_001bd5cc(const char *, ...);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, txt, DAT_00390e78, line); for (;;) {} } } while (0)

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
    HST_ASSERT(slot < SLOT_COUNT, DAT_003912c0, 3405);
    return DAT_0038ca8c[slot];
}

static inline int CurrentTrack(const SlotTable *t)
{
    return t->unk7b0;
}

static inline int StartedOk(int *handle)
{
    if (*handle < 0 || FUN_00063930(*handle) == 0) {
        *handle = -1;
        return 0;
    }
    return 1;
}

extern "C" void FUN_001c1f44(SlotOwner *self, int id)
{
    SlotTable *t = self->table;
    if (HasSlot(t, t->unk7b0)) {
        if (t->unk7ac >= 0) {
            FUN_000637c8(t->slot[CurrentTrack(t)], t->unk7ac);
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
        t->unk7ac = FUN_000636ac(t->slot[id], 0);
        float vol = SlotVolume(id);
        if (StartedOk(&t->unk7ac)) {
            int level = (int)(128.0f * vol);
            FUN_00063960(t->unk7ac, level, level);
        }
    }
}
