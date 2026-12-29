/* HSTMATCH module=hstp_trans_main.prx start=0x002131f4 end=0x00213330 symbol=FUN_002131f4 lang=c99 */
/* Clone of src/eboot/FUN_0020498c_0020498c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: shared the allocation and table store across the null path and used a zeroed four-word local array; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/chrsel_unit.h"

#define SHARED_OBJECT_SIZE 0xe0 /* size of one shared object */

extern u8 DAT_002cc260;
extern void *DAT_003f468c[]; /* shared object per kind, created on first use */
extern int FUN_00000bcc();
extern u32 * FUN_000934c8(void *);
extern void FUN_00095358();
extern void FUN_00095380();
extern void FUN_000953a8(float param_1,int param_2);

/* Unit constructor: attaches the shared object of the given kind (creating it the first time), resets its
   transform and clears the unit's own state. */
ChrSelUnit * FUN_002131f4(ChrSelUnit *self,int kind,u8 flag)
{
  u32 *shared;
  u32 local_values[4];
  
  self->unk0c = 0;
  self->unk10 = 0;
  self->unk14 = 0;
  self->unk20 = 0;
  self->unk24 = 0;
  self->unk28 = 0;
  self->unk2c = 0;
  self->unk30 = 0;
  self->unk34 = 0;
  self->unk38 = 0;
  self->unk3c = 0;
  self->unk08 = flag;
  self->unk09 = 0;
  self->kind = kind;
  if (DAT_003f468c[kind] == 0) {
    shared = (u32 *)FUN_00000bcc(SHARED_OBJECT_SIZE);
    if (shared != (u32 *)0x0) {
      shared = FUN_000934c8(shared);
    }
    DAT_003f468c[self->kind] = shared;
  }
  self->handle = DAT_003f468c[self->kind];
  local_values[0] = 0;
  local_values[1] = 0;
  local_values[2] = 0;
  local_values[3] = 0;
  FUN_00095380(self->handle,local_values);
  FUN_000953a8(1.0f,(int)self->handle);
  FUN_00095358(self->handle,&DAT_002cc260);
  self->unk44 = 0;
  self->unk48 = 0;
  self->unk4c = 0;
  self->unk50 = 0;
  self->unk40 = 1.0f;
  self->unk20 = 0;
  self->unk24 = 0;
  self->unk28 = 0;
  self->unk2c = 1.0f;
  self->unk6c = 0;
  self->flag = 0;
  self->unk75 = 0;
  self->unk76 = 0;
  self->unk77 = 0;
  self->unk78 = 0;
  return self;
}
