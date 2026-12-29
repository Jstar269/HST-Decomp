/* HSTMATCH module=hstp_trans_main.prx start=0x001367cc end=0x00136840 symbol=FUN_001367cc lang=c99 */
/* Clone of src/eboot/play_anim_direct_0012b360.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/avatar_obj.h"

extern int DAT_003e4878;
extern void FUN_001361c0(Avatar *,int,int,int,int,int,float);
extern int FUN_00136b98(Avatar *,int,int);

/* Plays the animation at index `DAT_003e4878 + offset` (offset 0 when the helper finds none). */
void FUN_001367cc(Avatar *self,int arg)
{
  int index = FUN_00136b98(self,self->unk35c,4);
  if (index != 0) {
    index = index + self->unk354;
  }
  FUN_001361c0(self,DAT_003e4878 + index,1,0,arg,1,-1.0f);
}
