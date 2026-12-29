/* HSTMATCH module=hstp_trans_main.prx start=0x0028e4ec end=0x0028e6bc symbol=FUN_0028e4ec lang=c99 */
/* Clone of src/eboot/effects_pool_ctor_0027d17c.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the pool entries are cleared by index and member; one result variable for the allocation; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/entry_pool.h"

extern u8 DAT_003b2f48;
extern EntryPoolObj *DAT_003f3b10;
extern PoolEntry *DAT_003f3b14;
extern void *FUN_00000a90();
extern void *FUN_00000bcc();
extern u32 * FUN_0001ec44();
extern void FUN_0001ef14();
extern void FUN_0001ef34();
extern u32 * FUN_0028cbb0();

/* Constructor: register as the global instance, allocate the entry pool and clear it (each entry ends with 1 in its last word), build the sub-object. */
EntryPoolObj * FUN_0028e4ec(EntryPoolObj *self)
{
  int count;
  void *sub;

  FUN_0001ec44();
  self->vtable = &DAT_003b2f48;
  self->sub = 0;
  DAT_003f3b10 = self;
  DAT_003f3b14 = FUN_00000a90(ENTRY_POOL_SLOTS * sizeof(PoolEntry));
  for (count = 0; count < ENTRY_POOL_SLOTS; count++) {
    DAT_003f3b14[count].yaw_deg = 0;
    DAT_003f3b14[count].distance = 0;
    DAT_003f3b14[count].fov = 0;
    DAT_003f3b14[count].height = 0;
    DAT_003f3b14[count].point_kind = 0;
    DAT_003f3b14[count].target_height = 0;
    DAT_003f3b14[count].shift_x = 0;
    DAT_003f3b14[count].shift_z = 0;
    DAT_003f3b14[count].unk20 = 0;
    DAT_003f3b14[count].unk24 = 0;
    DAT_003f3b14[count].unk28 = 0;
    DAT_003f3b14[count].unk2c = 0;
    DAT_003f3b14[count].key = 0;
    DAT_003f3b14[count].slots[0] = 0;
    DAT_003f3b14[count].slots[1] = 0;
    DAT_003f3b14[count].slots[2] = 1;
  }
  self->unk40 = 0;
  self->unk44 = 0;
  sub = FUN_00000bcc(0x80);
  if (sub != 0)
    sub = FUN_0028cbb0(sub);
  self->sub = sub;
  FUN_0001ef34(self,sub);
  FUN_0001ef14(self->sub,0);
  return self;
}
