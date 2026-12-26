/* HSTMATCH module=hstp_trans_main.prx start=0x001c0bb0 end=0x001c0ce8 symbol=FUN_001c0bb0 lang=c++ */
/* Clone of src/eboot/slot_play_se_001b2af0.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

struct SlotHolder_001c0bb0 {
    SlotTable *table;
};

extern "C" {
extern float DAT_0038ca8c[];
int FUN_000636ac(void *, int);
int FUN_00063930(int);
void FUN_00063960(int, int, int);
}

extern "C" {
void FUN_001bd5cc(const char *, ...);
extern const char DAT_00390e3c[], DAT_00390e78[]; /* the message and the file of an assertion */
extern const char DAT_0039129c[], DAT_003912c0[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_001bd5cc(DAT_00390e3c, text, DAT_00390e78, line); for (;;) {} }

static inline int HasSlot(SlotTable *o, int idx)
{
    int ok = idx < SLOT_COUNT;
    if (!ok)
        return ok;
    return o->slot[idx] != 0;
}

static inline float Volume(int idx)
{
    ASSERT((unsigned)idx < SLOT_COUNT, DAT_003912c0, 3194);
    return DAT_0038ca8c[idx];
}

static inline int PlaySlot(SlotTable *o, int idx)
{
    int handle;
    if (!HasSlot(o, idx)) {
        handle = -1;
        return handle;
    }
    handle = FUN_000636ac(o->slot[idx], 0);
    float vol = Volume(idx);
    int ok;
    if (handle < 0 || FUN_00063930(handle) == 0) {
        handle = -1;
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        int iv = (int)(vol * 128.0f);
        FUN_00063960(handle, iv, iv);
    }
    return handle;
}

extern "C" int FUN_001c0bb0(SlotHolder_001c0bb0 *holder, int index)
{
    SlotTable *o = holder->table;
    ASSERT(index >= 0 && index < 38, DAT_0039129c, 3184);
    int idx = index + 50;
    return PlaySlot(o, idx);
}
