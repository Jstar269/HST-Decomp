/* HSTMATCH module=hstp_trans_main.prx start=0x000953a8 end=0x00095448 symbol=FUN_000953a8 lang=c99 */
/* Clone of src/eboot/effect_float_scale_00093484.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries have the type of model_set.h, the two checks are nested, a cast is gone; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern float DAT_00378ad4[]; /* float scale table */
extern void FUN_00055c0c(float scale,ModelObj *model);
extern void FUN_0006f80c(float width,float depth,BlobShadow *entry);

/* Apply scale to the main model and, when the level is 1, to each entry of the heap table (weighted by the scale table). */
void FUN_000953a8(float scale,ModelSet *self)
{
  u32 i;

  if (self->model[MODEL_SLOT_MAIN] != 0) {
    FUN_00055c0c(scale,self->model[MODEL_SLOT_MAIN]);
    if (self->level == 1) {
      for (i = 0; i < MSET_ENTRY_COUNT; i++) {
        float weighted = scale * DAT_00378ad4[i];
        FUN_0006f80c(weighted,weighted,&self->entries[i]);
      }
    }
  }
}
