/* HSTMATCH module=EBOOT.BIN start=0x0027d17c end=0x0027d34c symbol=FUN_0027d17c lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the pool entries are cleared by index and member; one result variable for the allocation; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/entry_pool.h"

extern u8 DAT_00309c60;
extern EntryPoolObj *DAT_0034a7e0;
extern PoolEntry *DAT_0034a7e4;
extern void *FUN_00000a90();
extern void *FUN_00000bcc();
extern u32 * FUN_0001f06c();
extern void FUN_0001f1fc();
extern void FUN_0001f21c();
extern u32 * FUN_0027b8cc();

/* Constructor: register as the global instance, allocate the entry pool and clear it (each entry ends with 1 in its last word), build the sub-object. */
EntryPoolObj * FUN_0027d17c(EntryPoolObj *self)
{
  int count;
  void *sub;

  FUN_0001f06c();
  self->vtable = &DAT_00309c60;
  self->sub = 0;
  DAT_0034a7e0 = self;
  DAT_0034a7e4 = FUN_00000a90(ENTRY_POOL_SLOTS * sizeof(PoolEntry));
  for (count = 0; count < ENTRY_POOL_SLOTS; count++) {
    DAT_0034a7e4[count].yaw_deg = 0;
    DAT_0034a7e4[count].distance = 0;
    DAT_0034a7e4[count].fov = 0;
    DAT_0034a7e4[count].height = 0;
    DAT_0034a7e4[count].point_kind = 0;
    DAT_0034a7e4[count].target_height = 0;
    DAT_0034a7e4[count].shift_x = 0;
    DAT_0034a7e4[count].shift_z = 0;
    DAT_0034a7e4[count].unk20 = 0;
    DAT_0034a7e4[count].unk24 = 0;
    DAT_0034a7e4[count].unk28 = 0;
    DAT_0034a7e4[count].unk2c = 0;
    DAT_0034a7e4[count].key = 0;
    DAT_0034a7e4[count].slots[0] = 0;
    DAT_0034a7e4[count].slots[1] = 0;
    DAT_0034a7e4[count].slots[2] = 1;
  }
  self->unk40 = 0;
  self->unk44 = 0;
  sub = FUN_00000bcc(0x80);
  if (sub != 0)
    sub = FUN_0027b8cc(sub);
  self->sub = sub;
  FUN_0001f21c(self,sub);
  FUN_0001f1fc(self->sub,0);
  return self;
}
