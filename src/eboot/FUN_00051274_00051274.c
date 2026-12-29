/* HSTMATCH module=EBOOT.BIN start=0x00051274 end=0x00051344 symbol=FUN_00051274 lang=c99 */
/* Clone of src/sharing_main/FUN_00051b88_00051b88.c (hstclone.py tag u1r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): store the handle, signed dimensions and reciprocals; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

#include "hst/types.h"

extern int FUN_0004f5f0(void *,int,int,int,int,int);
extern int FUN_0004ff14(void *,int,int);
extern int FUN_0004ff6c(void *,int,int);
extern void FUN_00051358(ImageMetrics *);
extern u32 DAT_00311170;

void FUN_00051274(ImageMetrics *self,u32 param_2,u32 param_3,u32 param_4, u32 param_5)
{
  int uVar1;

  FUN_00051358(self);
  uVar1 = FUN_0004f5f0(&DAT_00311170,param_2,param_3,0,param_4,param_5);
  self->handle = uVar1;
  {
    int value = self->handle;
    uVar1 = FUN_0004ff14(&DAT_00311170,value,0);
  }
  self->width = uVar1;
  uVar1 = FUN_0004ff6c(&DAT_00311170,self->handle,0);
  self->height = uVar1;
  self->invWidth = 1.0f / (float)self->width;
  self->invHeight = 1.0f / (float)self->height;
}
