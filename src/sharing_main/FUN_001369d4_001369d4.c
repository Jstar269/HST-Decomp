/* HSTMATCH module=hstp_trans_main.prx start=0x001369d4 end=0x00136ae4 symbol=FUN_001369d4 lang=c99 */
/* Clone of src/eboot/FUN_0012b568_0012b568.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: restored signed arithmetic and typed helper/global values; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/avatar_obj.h"

extern int DAT_003e47f0;
extern int DAT_003e47f4;
extern int FUN_00136b98(Avatar *,int,int);

#define SELECT_NONE 0xffffffff /* no entry matches */

/* Maps the avatar's current animation to a selector code, or SELECT_NONE. */
u32 FUN_001369d4(Avatar *self)
{
  int row;
  u32 rel;
  int animId;
  int col;
  u32 result;
  
  row = FUN_00136b98(self,self->unk35c,0);
  animId = self->unk334;
  col = self->unk354;
  result = SELECT_NONE;
  if (animId >= 0 && animId <= DAT_003e47f4) {
    rel = animId - DAT_003e47f0;
    row = (int)rel / 2;
    col = (int)rel % 2;
  }
  if ((row == 0) && (col == 0)) {
    result = 7;
  }
  else if ((row == 0) && (col == 1)) {
    result = 4;
  }
  else if ((row == 3) && (col == 1)) {
    result = 10;
  }
  else if ((row == 4) && (col == 0)) {
    result = 4;
  }
  else if ((row == 5) && (col == 1)) {
    result = 0xd;
  }
  return result;
}
