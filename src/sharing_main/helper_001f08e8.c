/* HSTMATCH module=hstp_trans_main.prx start=0x001f08e8 end=0x001f09f4 symbol=FUN_001f08e8 lang=c99 */
/* Clone of src/eboot/helper_001e2694.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7/v21) corrected by an AI agent: used the owner-relative field offset +0x175c; readability pass; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

extern void FUN_00108f54();
extern void FUN_001f4118();
extern void FUN_0022da40();

/* Free the objects the result screen owns. */
void FUN_001f08e8(ResultScreen *self)
{
  void *obj;

  if (self->unk1f4 != 0) {
    FUN_00108f54(self->unk1f4,1);
  }
  obj = self->unk9b4;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk810;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk175c;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk1954;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk1d68;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk1958;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->unk1d64;
  if (obj != 0) {
    FUN_0022da40(obj,1,0);
  }
  obj = self->return_lay;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  obj = self->exhibition_lay;
  if (obj != 0) {
    FUN_00108f54(obj,1);
  }
  FUN_001f4118(self);
  if (self->overlay_lay != 0) {
    FUN_00108f54(self->overlay_lay,1);
  }
}
