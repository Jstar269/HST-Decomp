/* HSTMATCH module=EBOOT.BIN start=0x00118980 end=0x00118a5c symbol=FUN_00118980 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/deque_owner.h"

extern void FUN_0011c8f0(void *);
extern void FUN_00118cf8(void *, void *);
extern void FUN_00118cf0(void *, void *);
extern void FUN_00118304(void *, int);
extern void FUN_0011cca0(void *);
extern void FUN_00118a64(void *, void *);
extern void FUN_00118a5c(void *, void *);
extern void FUN_001182ac(void *, int);
extern void FUN_0001f294(void *);
#pragma opt_strength_reduction off

/* Clears the flag bytes, resets both containers (through temporary copies) and runs the base reset. */
void FUN_00118980(DequeOwner *o)
{
  char a[24];
  char b[24];
  int i;
  for (i = 0; i < OWNER_FLAG_COUNT; i++)
    o->flags[i] = 0;
  FUN_0011c8f0(&o->deque2e0);
  FUN_00118cf8(a, &o->deque2e0);
  FUN_00118cf0(a, &o->deque2e0);
  FUN_00118304(a, -1);
  FUN_0011cca0(&o->deque2f8);
  FUN_00118a64(b, &o->deque2f8);
  FUN_00118a5c(b, &o->deque2f8);
  FUN_001182ac(b, -1);
  FUN_0001f294(o);
  o->unk44 = 0;
}
