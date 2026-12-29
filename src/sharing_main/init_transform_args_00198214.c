/* HSTMATCH module=hstp_trans_main.prx start=0x00198214 end=0x0019825c symbol=FUN_00198214 lang=c99 */
/* Clone of src/eboot/init_transform_args_0018ba64.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/render_target.h"

extern void FUN_00198514(RenderTarget *);
extern RenderTarget *DAT_003ea86c;

/* Stores the render parameters in self, then flags the global instance for a camera re-setup. */
void FUN_00198214(float x, float y, float z, RenderTarget *self, void *chara, int arg50, int arg54, int arg58, float *rect)
{
  self->chara = chara;
  self->unk50 = arg50;
  self->unk54 = arg54;
  self->unk58 = arg58;
  self->unk70[0] = x;
  self->unk70[1] = y;
  self->unk70[2] = z;
  self->unk60[0] = rect[0];
  self->unk60[1] = rect[1];
  self->unk60[2] = rect[2];
  self->unk60[3] = rect[3];
  FUN_00198514(DAT_003ea86c);
}
