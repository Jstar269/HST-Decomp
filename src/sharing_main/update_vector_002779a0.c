/* HSTMATCH module=hstp_trans_main.prx start=0x002779a0 end=0x00277a18 symbol=FUN_002779a0 lang=c99 */
/* Clone of src/eboot/update_vector_00266a24.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: modeled the helper output as a four-word vector and typed object float fields; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mover.h"

extern float FUN_0000c6f4(float param_1,float param_2);
struct Vector4 {
  float value[3];
  int tail;
};
extern void FUN_00022540(struct Vector4 *out, const float *in);

/* Turns a movement vector into a heading (atan2 of x and z); when flag is 0 also latches the vector and clears the update flag. */
void FUN_002779a0(Mover *self,const float *delta,int flag)
{
  struct Vector4 local;
  float result;
  
  self->prevHeading = self->heading;
  FUN_00022540(&local,delta);
  local.tail = 0;
  result = FUN_0000c6f4(local.value[0],local.value[2]);
  self->heading = result;
  if (flag == 0) {
    self->unk150[0] = self->unk130[0];
    self->unk150[1] = self->unk130[1];
    self->unk150[2] = self->unk130[2];
    self->unk150[3] = self->unk130[3];
    self->unk160 = 0;
  }
  return;
}
