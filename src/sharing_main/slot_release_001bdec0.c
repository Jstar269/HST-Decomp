/* HSTMATCH module=hstp_trans_main.prx start=0x001bdec0 end=0x001bdfd8 symbol=FUN_001bdec0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (debug version of src/eboot/slot_release_001b498c.cpp; draft of lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

#define SHARE_LIMIT 2

extern const char DAT_00390e3c[];
extern const char DAT_00391030[];
extern const char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, ...);
extern void FUN_00063304(int, int);

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, txt, DAT_00390e78, line); for (;;) {} } } while (0)

static inline int *Entries(SlotTable *p) { return p->unk768; }

void FUN_001bdec0(SlotTable *p, int index)
{
    int *entry;
    int *q;
    int *qe;
    int n;
    int i;

    HST_ASSERT(0 <= index && index < 4, DAT_00391030, 2784);
    entry = &Entries(p)[index];
    if (p->unk768[index] == 0) return;
    n = 0;
    q = p->unk768;
    qe = p->unk778;
    if (q != qe) {
        do {
            if (*q == *entry) n++;
            q++;
        } while (q != qe);
    }
    if (n < SHARE_LIMIT) {
        for (i = 0; i < SLOT_COUNT; i++) {
            int c = (int)p->slot[i];
            if (c == *entry) {
                int v = (int)p->slot[i];
                if (v != 0) { FUN_00063304(v, 1); p->slot[i] = 0; }
                break;
            }
        }
    }
    *entry = 0;
    p->unk798[index] = 0;
}
