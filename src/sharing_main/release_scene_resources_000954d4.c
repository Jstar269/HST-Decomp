/* HSTMATCH module=hstp_trans_main.prx start=0x000954d4 end=0x00095578 symbol=FUN_000954d4 lang=c99 */
/* Clone of src/eboot/release_scene_resources_000935b0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7/v21) corrected by an AI agent: restored the float parameter and typed both helper calls; readability pass; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern void FUN_00059c1c(ModelObj *, float, int);
extern void FUN_0005ff00(ModelObj *, float);

/* Run the two helpers on the main, first and last model slots (those that exist). */
void FUN_000954d4(ModelSet *self,float arg)
{
  ModelObj *model;

  model = self->model[MODEL_SLOT_MAIN];
  if (model != 0) {
    FUN_00059c1c(model,arg,-1);
    FUN_0005ff00(model,arg);
  }
  model = self->model[0];
  if (model != 0) {
    FUN_00059c1c(model,arg,-1);
    FUN_0005ff00(model,arg);
  }
  model = self->model[5];
  if (model != 0) {
    FUN_00059c1c(model,arg,-1);
    FUN_0005ff00(model,arg);
  }
}
