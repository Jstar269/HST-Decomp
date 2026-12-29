/* HSTMATCH module=EBOOT.BIN start=0x00200df0 end=0x00200f48 symbol=FUN_00200df0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the four paired groups of quad items; exact match verified; names and types await human review. */
#define QUAD_ENTRY_COUNT 2

#include "hst/quad_config.h"

extern QuadConfig *DAT_0034a13c;
extern void FUN_000ffb3c(EntrySprite *, int);
extern void FUN_0010b8cc(void *, int, int);

/* For each of the two entries, shows one pane pair and hides the other depending on whether the entry
   is the current one; the hidden pane of the A/B pair also gets frame set from baseFrame plus (1 - i). */
void FUN_00200df0(QuadScreen *self)
{
    int current;
    EntrySprite **paneD;
    int i;
    EntrySprite **paneA;
    EntrySprite **paneB;
    EntrySprite **paneC;

    current = DAT_0034a13c->unk50;
    FUN_0010b8cc(self->widget, current, 2);
    i = 0;
    do {
        paneA = &self->items[68 + i].spr;
        paneB = &self->items[70 + i].spr;
        paneC = &self->items[72 + i].spr;
        paneD = &self->items[74 + i].spr;
        if (current == i) {
            FUN_000ffb3c(*paneA, 0);
            (*paneA)->frame = (*paneA)->baseFrame + (1 - i);
            FUN_000ffb3c(*paneC, 0);
            FUN_000ffb3c(*paneB, 1);
            FUN_000ffb3c(*paneD, 1);
        } else {
            FUN_000ffb3c(*paneA, 1);
            FUN_000ffb3c(*paneC, 1);
            FUN_000ffb3c(*paneB, 0);
            (*paneB)->frame = (*paneB)->baseFrame + (1 - i);
            FUN_000ffb3c(*paneD, 0);
        }
        i = i + 1;
    } while (i < QUAD_ENTRY_COUNT);
}
