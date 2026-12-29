/* HSTMATCH module=hstp_trans_main.prx start=0x000bd5ec end=0x000bd6f0 symbol=FUN_000bd5ec lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use AdhocNet and clear the slot array in a loop; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/adhoc_net.h"

extern u8 DAT_003b06bc;
extern char DAT_0037b37c[];
extern char DAT_0037b388[];
extern char DAT_0037b3a8[];
extern u32 * FUN_000114c0();
extern void FUN_000bd6f0();
extern void FUN_000bee48();
extern int FUN_002c7630();

/* Constructor: clears the service object and creates its semaphore. */
AdhocNet * FUN_000bd5ec(AdhocNet *self)
{
  int sema;
  int i;

  self->vtable = &DAT_003b06bc;
  self->unk44 = 0;
  self->unk48 = 0;
  self->unk4c = 0;
  self->unk50 = 0;
  self->unk54 = 0;
  self->unk178 = 0;
  self->matchingId = -1;
  self->unk17c = -1;
  self->unk198 = -1;
  self->unk270 = 0;
  self->unk284 = 0;
  FUN_000bee48();
  self->sema = -1;
  sema = FUN_002c7630(DAT_0037b37c,0,1,1,0);
  if (sema > 0) {
    self->sema = sema;
    FUN_000bd6f0(DAT_0037b388);
    self->unk26c = 0;
  } else {
    FUN_000bd6f0(DAT_0037b3a8,sema);
    self->unk26c = 0;
  }
  for (i = 0; i < ADHOC_SLOT_COUNT; i++) {
    self->slotAux[i] = 0;
  }
  self->unk278 = 0;
  FUN_000114c0(self->unk27c,0,8);
  return self;
}
