/* HSTMATCH module=hstp_trans_main.prx start=0x001f0048 end=0x001f00fc symbol=FUN_001f0048 lang=c99 data=0x00393d24 */
/* Clone of src/eboot/subobject_init_001e1e24.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x393d24-0x002ebe46) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/result_layout.h"

extern void FUN_00109a44(void *layout, char *path, int flag);
extern void FUN_00108e6c(void *layout, float value);
extern void FUN_001090f4(void *layout, int mode);
extern void FUN_00225e94(ModeNode **out, void *layout, char **names, int count);
extern void FUN_00225f18(LayoutItem *out, ModeNode **panes, LayoutEnt *ents, int count);
extern void FUN_002260f0(LayoutRef *out, ModeNode **panes, LayoutEnt *ents, int count);
extern void FUN_00226820(Animator *anim, void *layout);
extern void FUN_002266bc(Animator *anim, void *quad);

extern char *DAT_00393aec[];
extern LayoutEnt DAT_002d8068[];
extern LayoutEnt DAT_002d8194[];

/* Set up the rank layout: load it, look up its panes, items and refs, and start the two animators. */
void FUN_001f0048(ResultRank *self)
{
    FUN_00109a44(self->layout, "data/menu/result/result_rank/ranklayouter.lay", 0);
    FUN_00108e6c(self->layout, 2900.0f);
    FUN_001090f4(self->layout, -256);
    FUN_00225e94(self->panes, self->layout, DAT_00393aec, 1);
    FUN_00225f18(self->items, self->panes, DAT_002d8068, RANK_ITEMS);
    FUN_002260f0(self->refs, self->panes, DAT_002d8194, RANK_REFS);
    FUN_00226820(&self->layout_anim, self->layout);
    FUN_002266bc(&self->item_anim, self->items[2].quad);
}
