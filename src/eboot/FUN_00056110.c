/* HSTMATCH module=EBOOT.BIN start=0x00056110 end=0x00056198 symbol=FUN_00056110 lang=c99 */
/* Clone of src/sharing_main/FUN_00056d24.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): set the resource pointer and ownership flag; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern int FUN_00000bcc();
extern u32 FUN_00055eac();
extern void FUN_000562b8(ResourceRef *);

ResourceRef *FUN_00056110(ResourceRef *self,u32 param_2,u32 param_3)
{
  u32 *data;

  FUN_000562b8(self);
  data = (u32 *)FUN_00000bcc(0x10);
  if (data != 0) {
    for (int i = 0; i < 4; ++i)
      data[i] = 0;
    FUN_00055eac(data,param_2,param_3);
  }
  self->data = data;
  self->owned = 1;
  return self;
}
