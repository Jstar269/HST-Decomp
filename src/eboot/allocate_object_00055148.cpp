/* HSTMATCH module=EBOOT.BIN start=0x00055148 end=0x00055204 symbol=FUN_00055148 lang=c++ */
/* Clone of src/sharing_main/allocate_object_00055c68.cpp (hstclone.py tag u3r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the virtual receiver and its allocated resource; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern "C" StateResource *FUN_00000bcc(int);
extern "C" StateResource *FUN_00053670(StateResource *,int,int,int,int,int,int);

struct ResourceHost { virtual ~ResourceHost(); virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
  char pad04[0x88];
  StateResource *resource;
  u8 owned;
};

extern "C" bool FUN_00055148(ResourceHost *self,u32 param_2,u32 param_3,u32 param_4, u32 param_5,u32 param_6,u32 param_7)
{
  StateResource *resource;

  self->s2();
  resource = FUN_00000bcc(0x30);
  if (resource != 0) {
    resource = FUN_00053670(resource,param_2,param_3,param_4,param_5,param_6,param_7);
  }
  self->resource = resource;
  self->owned = 1;
  return self->resource->unk08 != 0;
}
