/* HSTMATCH module=hstp_trans_main.prx start=0x00051b88 end=0x00051c58 symbol=FUN_00051b88 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent (Codex, gpt-6.3-astra): store the handle, signed dimensions and reciprocals; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

#include "hst/types.h"

extern int FUN_0004fe78(void *,int,int,int,int,int);
extern int FUN_000507f0(void *,int,int);
extern int FUN_00050848(void *,int,int);
extern void FUN_00051c6c(ImageMetrics *);
extern u32 DAT_003ba4b0;

void FUN_00051b88(ImageMetrics *self,u32 param_2,u32 param_3,u32 param_4, u32 param_5)
{
  int uVar1;

  FUN_00051c6c(self);
  uVar1 = FUN_0004fe78(&DAT_003ba4b0,param_2,param_3,0,param_4,param_5);
  self->handle = uVar1;
  {
    int value = self->handle;
    uVar1 = FUN_000507f0(&DAT_003ba4b0,value,0);
  }
  self->width = uVar1;
  uVar1 = FUN_00050848(&DAT_003ba4b0,self->handle,0);
  self->height = uVar1;
  self->invWidth = 1.0f / (float)self->width;
  self->invHeight = 1.0f / (float)self->height;
}
