/* HSTMATCH module=hstp_trans_main.prx start=0x0020f5c0 end=0x0020f718 symbol=FUN_0020f5c0 lang=c99 */
/* Clone of src/eboot/update_quad_slot_labels_00200df0.c (hstclone.py tag s10170158a1r1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): index the four paired groups of quad items; exact match verified; names and types await human review. */
#define QUAD_ENTRY_COUNT 2

#include "hst/quad_config.h"

extern QuadConfig *DAT_003f3474;
extern void FUN_00105470(EntrySprite *, int);
extern void FUN_00111aa4(void *, int, int);

/* For each of the two entries, shows one pane pair and hides the other depending on whether the entry
   is the current one; the hidden pane of the A/B pair also gets frame set from baseFrame plus (1 - i). */
void FUN_0020f5c0(QuadScreen *self)
{
    int current;
    EntrySprite **paneD;
    int i;
    EntrySprite **paneA;
    EntrySprite **paneB;
    EntrySprite **paneC;

    current = DAT_003f3474->unk50;
    FUN_00111aa4(self->widget, current, 2);
    i = 0;
    do {
        paneA = &self->items[68 + i].spr;
        paneB = &self->items[70 + i].spr;
        paneC = &self->items[72 + i].spr;
        paneD = &self->items[74 + i].spr;
        if (current == i) {
            FUN_00105470(*paneA, 0);
            (*paneA)->frame = (*paneA)->baseFrame + (1 - i);
            FUN_00105470(*paneC, 0);
            FUN_00105470(*paneB, 1);
            FUN_00105470(*paneD, 1);
        } else {
            FUN_00105470(*paneA, 1);
            FUN_00105470(*paneC, 1);
            FUN_00105470(*paneB, 0);
            (*paneB)->frame = (*paneB)->baseFrame + (1 - i);
            FUN_00105470(*paneD, 0);
        }
        i = i + 1;
    } while (i < QUAD_ENTRY_COUNT);
}
