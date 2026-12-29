/* HSTMATCH module=EBOOT.BIN start=0x00186378 end=0x0018659c symbol=FUN_00186378 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the settings are a record and the slots are indexed; exact match verified; names and types await human review. */

#include "hst/types.h"
#include "hst/slide_screen.h"

typedef struct {
    int v[5];
} Table5;

extern Table5 DAT_002e0988;
extern void FUN_000ffb3c(u32, int);
typedef struct {
    char pad00[0x584];
    int mode;
    int counts[5];
} SlotSettings;

extern SlotSettings *FUN_0016bc70(void);

/* Shows or hides groups of slot widgets according to the per-category counts of the current mode (1: one slot each, 2: two, 3: three). */
void FUN_00186378(SlideScreen *self)
{
    int *counts = FUN_0016bc70()->counts;
    Table5 order = DAT_002e0988;  /* category index of each of the five columns */

    switch (FUN_0016bc70()->mode) {  /* current mode */
    case 1: {
        int i;

        for (i = 0; i < 5; i++) {
            SlideSlot *slot = &self->slots[71 + i];
            if (counts[order.v[i]] > 0) {
                FUN_000ffb3c(slot->handle, 0);
            } else {
                FUN_000ffb3c(slot->handle, 1);
            }
        }
        break;
    }
    case 2: {
        int i;
        int j;

        for (i = 0; i < 5; i++) {
            for (j = 0; j < 2; j++) {
                u32 *handle = &self->slots[78 + i + j * 5].handle;
                if (counts[order.v[i]] >= j + 1) {
                    FUN_000ffb3c(*handle, 0);
                } else {
                    FUN_000ffb3c(*handle, 1);
                }
            }
        }
        break;
    }
    case 3: {
        int i;
        int j;

        for (i = 0; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                u32 *handle = &self->slots[91 + i + j * 5].handle;
                if (counts[order.v[i]] >= j + 1) {
                    FUN_000ffb3c(*handle, 0);
                } else {
                    FUN_000ffb3c(*handle, 1);
                }
            }
        }
        break;
    }
    }
}
