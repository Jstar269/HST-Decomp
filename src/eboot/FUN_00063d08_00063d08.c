/* HSTMATCH module=EBOOT.BIN start=0x00063d08 end=0x00063dc8 symbol=FUN_00063d08 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent: restored the object and float parameter positions from the EABI register evidence; fields through RampObj; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/ramp_obj.h"

extern void FUN_000513a0();

void FUN_00063d08(RampObj *param_1,float param_2,int param_3,float param_4)
{
  param_1->from.x = 1.0f;
  param_1->from.y = 1.0f;
  param_1->from.z = 1.0f;
  param_1->from.w = 1.0f;
  param_1->to.x = 1.0f;
  param_1->to.y = 1.0f;
  param_1->to.z = 1.0f;
  param_1->to.w = 0.0f;
  param_1->duration = (float)param_3;
  param_1->remaining = (float)param_3;
  param_1->unk10 = -1.0f;
  FUN_000513a0(param_1->handle,0);
  param_1->unk40 = 1;
  param_1->unk41 = 0;
  if (param_4 < 0.0f) {
    param_4 = RAMP_DEFAULT_LIMIT;
  }
  param_1->limit = param_4;
  param_1->unk50 = 0;
  param_1->unk51 = 0;
  param_1->unk52 = 1;
  param_1->unk53 = 1;
  param_1->unk54 = param_2;
}
