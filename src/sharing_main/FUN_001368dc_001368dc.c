/* HSTMATCH module=hstp_trans_main.prx start=0x001368dc end=0x001369d4 symbol=FUN_001368dc lang=c99 */
/* Clone of src/eboot/FUN_0012b470_0012b470.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/avatar_obj.h"

extern float DAT_00381abc;
extern int DAT_003e47f0[];
extern void FUN_001361c0(Avatar *,int,int,int,int,int,float);
extern int FUN_001369d4(Avatar *);
extern int FUN_00136b98(Avatar *,int,int);

/* Starts an animation: the selected entry when FUN_001369d4 gives one, else the current or the default animation. */
void FUN_001368dc(Avatar *self,int step,u32 arg)
{
  int selector = FUN_001369d4(self);
  if (selector < 0) {
    int index = FUN_00136b98(self,self->unk35c,0);
    int offset = index * 2;
    int base = self->unk354;
    int address = base + offset;
    int current = self->unk334;
    if (current >= 0) {
      FUN_001361c0(self,current,1,0,1,1,-1.0f);
    } else {
      FUN_001361c0(self,DAT_003e47f0[0] + address,1,0,1,1,-1.0f);
    }
  } else {
    selector = selector + step;
    FUN_001361c0(self,DAT_003e47f0[selector],1,0,arg,1,DAT_00381abc);
  }
}
