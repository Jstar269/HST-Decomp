/* HSTMATCH module=hstp_trans_main.prx start=0x00297ebc end=0x00297f98 symbol=FUN_00297ebc lang=c99 */
/* Clone of src/eboot/FUN_00286790_00286790.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0c) corrected by an AI agent: typed the four global values and destination fields as float; readability pass; exact match verified; names and types await human review. */
#include "hst/cmd_actor.h"

extern float DAT_002cc280;
extern float DAT_002cc284;
extern float DAT_002cc288;
extern float DAT_002cc28c;
extern unsigned char DAT_003b2f94;
extern void FUN_00298404(CmdActor *);
extern void *FUN_0029adf0(char *);

/* CmdActor constructor. */
CmdActor * FUN_00297ebc(CmdActor *self)
{
  self->vtbl = &DAT_003b2f94;
  self->res = 0;
  self->objA = 0;
  self->objB = 0;
  self->name = 0;
  self->pos.x = DAT_002cc280;
  self->pos.y = DAT_002cc284;
  self->pos.z = DAT_002cc288;
  self->pos.w = DAT_002cc28c;
  self->unk30 = 0;
  self->unk34 = 0;
  self->unk38 = 0;
  self->unk3c = -1;
  self->unk40 = -1;
  self->unk4c = -1;
  self->unk50 = 1.5f;
  self->unk54 = 1;
  self->enabled = 0;
  self->unk56 = 0;
  self->unk57 = 1;
  self->unk58 = 0;
  self->unk59 = 0;
  self->unk5a = 0;
  self->unk5b = 0;
  self->unk5c = 0;
  self->unk60 = 0;
  FUN_0029adf0(self->alloc64);
  FUN_00298404(self);
  self->unk44 = 1.0f;
  self->unk48 = 1.0f;
  return self;
}
