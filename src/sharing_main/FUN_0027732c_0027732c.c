/* HSTMATCH module=hstp_trans_main.prx start=0x0027732c end=0x002773c8 symbol=FUN_0027732c lang=c99 */
/* Clone of src/eboot/FUN_00266424_00266424.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: typed the final copied state field as float; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mover.h"

extern void FUN_00055b64();
extern void FUN_00059e58();
extern void FUN_0005fec8();
extern float FUN_001340b0(float param_1,float param_2);
extern void FUN_00277794();
extern void FUN_002778c8();
extern void FUN_00277a98();

/* Per-frame update: steps the vector, refreshes the heading and updates the body (and the optional second body). */
void FUN_0027732c(Mover *self)
{
  MoverBody *body;
  float heading;
  
  FUN_002778c8(self);
  heading = FUN_001340b0(self->heading,self->prevHeading);
  self->heading = heading;
  FUN_00277a98(self);
  body = self->body;
  FUN_00059e58(body);
  FUN_0005fec8(body);
  if (self->body2 != 0) {
    FUN_00055b64(self->body2,self->body->unk30);
    body = self->body2;
    FUN_00059e58(body);
    FUN_0005fec8(body);
  }
  FUN_00277794(self);
  self->body->unk80 = self->body->tracks[0].value;
}
