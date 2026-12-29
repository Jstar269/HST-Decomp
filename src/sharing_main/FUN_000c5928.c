/* HSTMATCH module=hstp_trans_main.prx start=0x000c5928 end=0x000c5c78 symbol=FUN_000c5928 lang=c99 */
/* Clone of src/eboot/FUN_000c2158.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/body_obj.h"

extern u32 DAT_003b06f0;  /* vtable */
extern float DAT_002cc260;
extern float DAT_002cc264;
extern float DAT_002cc268;
extern float DAT_002cc26c;
extern float DAT_002cc270;
extern float DAT_002cc274;
extern float DAT_002cc278;
extern float DAT_002cc27c;
extern float DAT_002cc280;
extern float DAT_002cc284;
extern float DAT_002cc288;
extern float DAT_002cc28c;
extern float DAT_002cc290;
extern float DAT_002cc294;
extern float DAT_002cc298;
extern float DAT_002cc29c;

/* Constructor: zero the vectors, copy the constant block into the three float blocks. */
BodyObj *FUN_000c5928(BodyObj *self)
{
  self->vtbl = &DAT_003b06f0;
  self->unk04 = 3;
  self->vec10.x = 0;
  self->vec10.y = 0;
  self->vec10.z = 0;
  self->vec10.w = 1.0f;
  self->vec20.x = 0;
  self->vec20.y = 0;
  self->vec20.z = 0;
  self->vec20.w = 0;
  self->vec30.x = 0;
  self->vec30.y = 0;
  self->vec30.z = 0;
  self->vec30.w = 1.0f;
  self->vec40.x = 0;
  self->vec40.y = 0;
  self->vec40.z = 0;
  self->vec40.w = 0;
  self->block50.r0.x = DAT_002cc260;
  self->block50.r0.y = DAT_002cc264;
  self->block50.r0.z = DAT_002cc268;
  self->block50.r0.w = DAT_002cc26c;
  self->block50.r1.x = DAT_002cc270;
  self->block50.r1.y = DAT_002cc274;
  self->block50.r1.z = DAT_002cc278;
  self->block50.r1.w = DAT_002cc27c;
  self->block50.r2.x = DAT_002cc280;
  self->block50.r2.y = DAT_002cc284;
  self->block50.r2.z = DAT_002cc288;
  self->block50.r2.w = DAT_002cc28c;
  self->block50.r3.x = DAT_002cc290;
  self->block50.r3.y = DAT_002cc294;
  self->block50.r3.z = DAT_002cc298;
  self->block50.r3.w = DAT_002cc29c;
  self->block90.r0.x = DAT_002cc260;
  self->block90.r0.y = DAT_002cc264;
  self->block90.r0.z = DAT_002cc268;
  self->block90.r0.w = DAT_002cc26c;
  self->block90.r1.x = DAT_002cc270;
  self->block90.r1.y = DAT_002cc274;
  self->block90.r1.z = DAT_002cc278;
  self->block90.r1.w = DAT_002cc27c;
  self->block90.r2.x = DAT_002cc280;
  self->block90.r2.y = DAT_002cc284;
  self->block90.r2.z = DAT_002cc288;
  self->block90.r2.w = DAT_002cc28c;
  self->block90.r3.x = DAT_002cc290;
  self->block90.r3.y = DAT_002cc294;
  self->block90.r3.z = DAT_002cc298;
  self->block90.r3.w = DAT_002cc29c;
  self->blockd0.r0.x = DAT_002cc260;
  self->blockd0.r0.y = DAT_002cc264;
  self->blockd0.r0.z = DAT_002cc268;
  self->blockd0.r0.w = DAT_002cc26c;
  self->blockd0.r1.x = DAT_002cc270;
  self->blockd0.r1.y = DAT_002cc274;
  self->blockd0.r1.z = DAT_002cc278;
  self->blockd0.r1.w = DAT_002cc27c;
  self->blockd0.r2.x = DAT_002cc280;
  self->blockd0.r2.y = DAT_002cc284;
  self->blockd0.r2.z = DAT_002cc288;
  self->blockd0.r2.w = DAT_002cc28c;
  self->blockd0.r3.x = DAT_002cc290;
  self->blockd0.r3.y = DAT_002cc294;
  self->blockd0.r3.z = DAT_002cc298;
  self->blockd0.r3.w = DAT_002cc29c;
  self->unk134 = 1;
  self->unk170 = 0x7f7fffff;
  self->unk174 = 0;
  self->unk17c = 0;
  self->unk180 = 0;
  self->unk1d0 = 0;
  self->counter = 0;
  self->unk110 = 0.0327f;
  self->drag = 0.056f;
  self->gravity = 9.8f;
  self->unk120 = 0;
  self->unk124 = 0;
  self->unk128 = 0;
  self->unk12c = 0;
  self->unk12c = 0;
  return self;
}
