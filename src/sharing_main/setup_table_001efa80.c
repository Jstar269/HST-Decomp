/* HSTMATCH module=hstp_trans_main.prx start=0x001efa80 end=0x001efb88 symbol=FUN_001efa80 lang=c99 data=0x00393bd0 */
/* Clone of src/eboot/setup_table_001e185c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x393bd0-0x002ebcf3) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/result_layout.h"

enum { OVERALL_ITEMS = 5 };

typedef struct ResultOverall {
    char pad[0xd4];
    void *layout;                      /* 0xd4 */
    ModeNode *panes[1];                /* 0xd8 */
    LayoutItem items[OVERALL_ITEMS];   /* 0xdc */
    int item_left[OVERALL_ITEMS];      /* 0x140 */
    int item_right[OVERALL_ITEMS];     /* 0x154 */
    Animator anim;                     /* 0x168 */
} ResultOverall;

extern void FUN_00109a44(void *layout, char *path, int flag);
extern void FUN_00108e6c(void *layout, float value);
extern void FUN_001090f4(void *layout, int mode);
extern void FUN_00225e94(ModeNode **out, void *layout, char **names, int count);
extern void FUN_00225f18(LayoutItem *out, ModeNode **panes, LayoutEnt *ents, int count);
extern void FUN_00226820(Animator *anim, void *layout);
extern char *DAT_00393a50[];
extern LayoutEnt DAT_002d7400[];

/* Set up the overall-result layout: load it, look up the panes and items, and cache each item's left/right edges. */
void FUN_001efa80(ResultOverall *self)
{
    FUN_00109a44(self->layout, "data/menu/result/result_main/result_sougou.lay", 0);
    FUN_00108e6c(self->layout, 2900.0f);
    FUN_001090f4(self->layout, -256);
    FUN_00225e94(self->panes, self->layout, DAT_00393a50, 1);
    FUN_00225f18(self->items, self->panes, DAT_002d7400, OVERALL_ITEMS);
    for (int i = 0; i < OVERALL_ITEMS; i++) {
        self->item_left[i] = self->items[i].quad->left;
        self->item_right[i] = self->items[i].quad->right;
    }
    FUN_00226820(&self->anim, self->layout);
}
