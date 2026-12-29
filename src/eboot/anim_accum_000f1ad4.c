/* HSTMATCH module=EBOOT.BIN start=0x000f1ad4 end=0x000f1b38 symbol=FUN_000f1ad4 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): typed fields; the two rows are indexed; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

typedef struct AnimPane {
    char pad00[0x58];
    PaneQuad *items[2];
    char pad60[0x10];
    float base;
    char pad74[0x10];
    float offset[];
} AnimPane;

extern float DAT_002d7800;

void FUN_000f1ad4(AnimPane *self, int idx, float v)
{
    PaneQuad *p;
    short cur;
    short prev;
    short diff;
    self->offset[idx] = v * DAT_002d7800;
    if (idx >= 2)
        return;
    p = self->items[idx];
    cur = (short)(self->base + self->offset[idx]);
    prev = p->x0;
    p->x0 = cur;
    diff = cur - prev;
    p->x1 += diff;
}
