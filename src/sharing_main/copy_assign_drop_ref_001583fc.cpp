/* HSTMATCH module=hstp_trans_main.prx start=0x001583fc end=0x001584a0 symbol=FUN_001583fc lang=c++ */
/* Clone of src/eboot/copy_assign_drop_ref_0014c914.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: the address-taken `last` (the node-list sentinel address, local_c in Ghidra) assigned after the field copies, just before the call; readability pass; exact match verified; names and types await human review. */
#include "hst/module_ctx.h"

extern "C" {
extern void FUN_0015b32c(...);
}
struct VC_0 { virtual ~VC_0(); };

/* Copy assignment of a context: drop the running child, copy the scalar fields, clear the node list. */
extern "C" ModuleCtx * FUN_001583fc(ModuleCtx *self,ModuleCtx *other)
{
  VC_0 *owned;
  u8 eraseResult [4];
  DListLinks *first;
  DListLinks *last;
  
  owned = (VC_0 *)self->owned;
  if (owned != 0) {
    delete owned;
    self->owned = 0;
  }
  self->table = other->table;
  self->module = other->module;
  self->arg = other->arg;
  self->flag = other->flag;
  self->cur = other->cur;
  self->owned = 0;
  last = &self->nodes.sentinel;
  first = self->nodes.sentinel.next;
  FUN_0015b32c(eraseResult,&self->nodes,&first,&last);
  return self;
}
