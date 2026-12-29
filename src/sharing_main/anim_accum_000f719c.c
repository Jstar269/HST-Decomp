/* HSTMATCH module=hstp_trans_main.prx start=0x000f719c end=0x000f7200 symbol=FUN_000f719c lang=c99 */
/* Clone of src/eboot/anim_accum_000f1ad4.c (hstclone.py tag c22rt2s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed fields; the two rows are indexed; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

typedef struct AnimPane {
    char pad00[0x58];
    PaneQuad *items[2];
    char pad60[0x10];
    float base;
    char pad74[0x10];
    float offset[];
} AnimPane;

extern float DAT_0037e5d8;

void FUN_000f719c(AnimPane *self, int idx, float v)
{
    PaneQuad *p;
    short cur;
    short prev;
    short diff;
    self->offset[idx] = v * DAT_0037e5d8;
    if (idx >= 2)
        return;
    p = self->items[idx];
    cur = (short)(self->base + self->offset[idx]);
    prev = p->x0;
    p->x0 = cur;
    diff = cur - prev;
    p->x1 += diff;
}
