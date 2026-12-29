/* HSTMATCH module=hstp_trans_main.prx start=0x001f0c34 end=0x001f0ca8 symbol=FUN_001f0c34 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): write both fields of the score pane item; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

typedef struct ScorePane {
    char pad00[0x60];
    PaneItem *item;
} ScorePane;

typedef struct ScoreOwner {
    char pad00[0x3c];
    ScorePane *pane;
} ScoreOwner;

extern int DAT_00393850;
extern unsigned char DAT_003eaaf0;
extern void FUN_00105470(PaneItem *);

void FUN_001f0c34(ScoreOwner *self)
{
    int score;
    PaneItem *item;

    FUN_00105470(self->pane->item);
    if (DAT_003eaaf0 == 1) {
        score = DAT_00393850 + 1;
        item = self->pane->item;
        item->unk24 = score;
        item->unk28 = score;
    } else {
        score = DAT_00393850;
        item = self->pane->item;
        item->unk24 = score;
        item->unk28 = score;
    }
}
