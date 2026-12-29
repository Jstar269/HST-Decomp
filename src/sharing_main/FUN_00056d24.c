/* HSTMATCH module=hstp_trans_main.prx start=0x00056d24 end=0x00056dac symbol=FUN_00056d24 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent (Codex, gpt-6.3-astra): set the resource pointer and ownership flag; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern int FUN_00000bcc();
extern u32 FUN_00056a58();
extern void FUN_00056ecc(ResourceRef *);

ResourceRef *FUN_00056d24(ResourceRef *self,u32 param_2,u32 param_3)
{
  u32 *data;

  FUN_00056ecc(self);
  data = (u32 *)FUN_00000bcc(0x10);
  if (data != 0) {
    for (int i = 0; i < 4; ++i)
      data[i] = 0;
    FUN_00056a58(data,param_2,param_3);
  }
  self->data = data;
  self->owned = 1;
  return self;
}
