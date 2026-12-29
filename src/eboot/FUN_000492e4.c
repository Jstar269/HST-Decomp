/* HSTMATCH module=EBOOT.BIN start=0x000492e4 end=0x00049350 symbol=FUN_000492e4 lang=c99 */
/* Clone of src/sharing_main/FUN_00049194.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the virtual base and its adjustment; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct VirtualBase {
  u8 *vtable;
  char pad04[0x1b0 - 4];
  int delta;
} VirtualBase;

typedef struct Object {
  VirtualBase *shared;
  u8 *vtable;
  char pad08[0x30 - 8];
  VirtualBase base;
} Object;

extern u8 DAT_00306f98;
extern u8 DAT_00306fa4;
extern void FUN_000493d0();
extern u32 * FUN_00056b98();

Object *FUN_000492e4(Object *self,short construct)
{
  if (construct != 0) {
    self->shared = &self->base;
    FUN_00056b98(&self->base);
  }
  self->vtable = &DAT_00306f98;
  self->shared->vtable = &DAT_00306fa4;
  self->shared->delta = (int)&self->base - (int)self->shared;
  FUN_000493d0(self,&DAT_00306fa4);
  return self;
}
