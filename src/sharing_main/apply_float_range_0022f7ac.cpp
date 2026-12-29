/* HSTMATCH module=hstp_trans_main.prx start=0x0022f7ac end=0x0022f8ac symbol=FUN_0022f7ac lang=c++ */
/* Clone of src/eboot/apply_float_range_00220238.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v0) corrected by an AI agent: typed nested float fields and used a const-reference clamp helper; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/fade_pane.h"
#include "hst/slot_block.h"

extern "C" {
extern u32 DAT_0039835c;
extern float DAT_00398f18;
extern float DAT_00398f48;
extern float DAT_00398f4c;
extern SetupData * DAT_003ea8e8;
extern float DAT_003f3530;
extern float DAT_003f3534;
extern void FUN_00105470(u32 *, int);
extern void FUN_00108dac(FadePane *);
extern void FUN_0022f8e4(FadePane *);
extern u32 FUN_00280524(SetupTable *);
}

static inline float Clamp_20220238(const float &value, const float &low, const float &high)
{
  return value < low ? low : (!(value > high) ? value : high);
}

/* Starts the fade (unless the query on the global says otherwise): sets the timer to its start value,
   stores the flag, moves the node to its saved offsets, clamps the alpha and refreshes the colour. */
extern "C" void FUN_0022f7ac(FadePane *self,u8 flag)
{
  u32 query;
  float alpha;
  
  query = FUN_00280524(&DAT_003ea8e8->table);
  if ((query & 0xff) == 0) {
    self->timer = DAT_0039835c;
    self->unk74 = flag;
    FUN_0022f8e4(self);
    self->node->x = DAT_003f3530;
    self->node->y = DAT_003f3534;
    alpha = Clamp_20220238(DAT_00398f18, DAT_00398f48, DAT_00398f4c);
    self->node->alpha = alpha;
    FUN_00108dac(self);
    FUN_00105470(self->color,self->unk74 != 0 ^ 1);
  }
}
