/* HSTMATCH module=hstp_trans_main.prx start=0x00095b54 end=0x00095ba0 symbol=FUN_00095b54 lang=c99 */
/* Clone of src/eboot/set_float4_00093c30.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: typed the copied argument as a four-float record; readability pass; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern void FUN_000963ec();

/* Copy the four-float value and hand it, with the main model, to the setter for the unk80 area. */
void FUN_00095b54(ModelSet *self,Float4 *value)
{
  Float4 local;
  local = *value;
  FUN_000963ec(self->unk80,&local,self->model[MODEL_SLOT_MAIN]);
}
