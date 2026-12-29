/* HSTMATCH module=hstp_trans_main.prx start=0x00123b54 end=0x00123c30 symbol=FUN_00123b54 lang=c99 */
/* Clone of src/eboot/reset_state_and_containers_00118980.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/deque_owner.h"

extern void FUN_00127ac4(void *);
extern void FUN_00123ecc(void *, void *);
extern void FUN_00123ec4(void *, void *);
extern void FUN_001234d8(void *, int);
extern void FUN_00127e74(void *);
extern void FUN_00123c38(void *, void *);
extern void FUN_00123c30(void *, void *);
extern void FUN_00123480(void *, int);
extern void FUN_0001f054(void *);

/* Clears the flag bytes, resets both containers (through temporary copies) and runs the base reset. */
void FUN_00123b54(DequeOwner *o)
{
  char a[24];
  char b[24];
  int i;
  for (i = 0; i < OWNER_FLAG_COUNT; i++)
    o->flags[i] = 0;
  FUN_00127ac4(&o->deque2e0);
  FUN_00123ecc(a, &o->deque2e0);
  FUN_00123ec4(a, &o->deque2e0);
  FUN_001234d8(a, -1);
  FUN_00127e74(&o->deque2f8);
  FUN_00123c38(b, &o->deque2f8);
  FUN_00123c30(b, &o->deque2f8);
  FUN_00123480(b, -1);
  FUN_0001f054(o);
  o->unk44 = 0;
}
