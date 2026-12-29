/* HSTMATCH module=EBOOT.BIN start=0x00093484 end=0x00093524 symbol=FUN_00093484 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: the two tables are read as typed arrays; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries have the type of model_set.h, the two checks are nested, a cast is gone; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern float DAT_002d28b8[]; /* float scale table */
extern void FUN_000550ec(float scale,ModelObj *model);
extern void FUN_0006e110(float width,float depth,BlobShadow *entry);

/* Apply scale to the main model and, when the level is 1, to each entry of the heap table (weighted by the scale table). */
void FUN_00093484(float scale,ModelSet *self)
{
  u32 i;

  if (self->model[MODEL_SLOT_MAIN] != 0) {
    FUN_000550ec(scale,self->model[MODEL_SLOT_MAIN]);
    if (self->level == 1) {
      for (i = 0; i < MSET_ENTRY_COUNT; i++) {
        float weighted = scale * DAT_002d28b8[i];
        FUN_0006e110(weighted,weighted,&self->entries[i]);
      }
    }
  }
}
