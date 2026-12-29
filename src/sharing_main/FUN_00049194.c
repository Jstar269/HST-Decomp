/* HSTMATCH module=hstp_trans_main.prx start=0x00049194 end=0x00049200 symbol=FUN_00049194 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v16); corrected by an AI agent (Codex, gpt-6.3-astra): type the virtual base and its adjustment; exact match verified; names and types await human review. */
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

extern u8 DAT_003b0264;
extern u8 DAT_003b0270;
extern void FUN_00049280();
extern u32 * FUN_000577ec();

Object *FUN_00049194(Object *self,short construct)
{
  if (construct != 0) {
    self->shared = &self->base;
    FUN_000577ec(&self->base);
  }
  self->vtable = &DAT_003b0264;
  self->shared->vtable = &DAT_003b0270;
  self->shared->delta = (int)&self->base - (int)self->shared;
  FUN_00049280(self,&DAT_003b0270);
  return self;
}
