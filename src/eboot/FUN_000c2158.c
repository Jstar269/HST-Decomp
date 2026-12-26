/* HSTMATCH module=EBOOT.BIN start=0x000c2158 end=0x000c24a8 symbol=FUN_000c2158 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/body_obj.h"

extern u32 DAT_00307424;  /* vtable */
extern float DAT_002bc410;
extern float DAT_002bc414;
extern float DAT_002bc418;
extern float DAT_002bc41c;
extern float DAT_002bc420;
extern float DAT_002bc424;
extern float DAT_002bc428;
extern float DAT_002bc42c;
extern float DAT_002bc430;
extern float DAT_002bc434;
extern float DAT_002bc438;
extern float DAT_002bc43c;
extern float DAT_002bc440;
extern float DAT_002bc444;
extern float DAT_002bc448;
extern float DAT_002bc44c;

/* Constructor: zero the vectors, copy the constant block into the three float blocks. */
BodyObj *FUN_000c2158(BodyObj *self)
{
  self->vtbl = &DAT_00307424;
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
  self->block50.r0.x = DAT_002bc410;
  self->block50.r0.y = DAT_002bc414;
  self->block50.r0.z = DAT_002bc418;
  self->block50.r0.w = DAT_002bc41c;
  self->block50.r1.x = DAT_002bc420;
  self->block50.r1.y = DAT_002bc424;
  self->block50.r1.z = DAT_002bc428;
  self->block50.r1.w = DAT_002bc42c;
  self->block50.r2.x = DAT_002bc430;
  self->block50.r2.y = DAT_002bc434;
  self->block50.r2.z = DAT_002bc438;
  self->block50.r2.w = DAT_002bc43c;
  self->block50.r3.x = DAT_002bc440;
  self->block50.r3.y = DAT_002bc444;
  self->block50.r3.z = DAT_002bc448;
  self->block50.r3.w = DAT_002bc44c;
  self->block90.r0.x = DAT_002bc410;
  self->block90.r0.y = DAT_002bc414;
  self->block90.r0.z = DAT_002bc418;
  self->block90.r0.w = DAT_002bc41c;
  self->block90.r1.x = DAT_002bc420;
  self->block90.r1.y = DAT_002bc424;
  self->block90.r1.z = DAT_002bc428;
  self->block90.r1.w = DAT_002bc42c;
  self->block90.r2.x = DAT_002bc430;
  self->block90.r2.y = DAT_002bc434;
  self->block90.r2.z = DAT_002bc438;
  self->block90.r2.w = DAT_002bc43c;
  self->block90.r3.x = DAT_002bc440;
  self->block90.r3.y = DAT_002bc444;
  self->block90.r3.z = DAT_002bc448;
  self->block90.r3.w = DAT_002bc44c;
  self->blockd0.r0.x = DAT_002bc410;
  self->blockd0.r0.y = DAT_002bc414;
  self->blockd0.r0.z = DAT_002bc418;
  self->blockd0.r0.w = DAT_002bc41c;
  self->blockd0.r1.x = DAT_002bc420;
  self->blockd0.r1.y = DAT_002bc424;
  self->blockd0.r1.z = DAT_002bc428;
  self->blockd0.r1.w = DAT_002bc42c;
  self->blockd0.r2.x = DAT_002bc430;
  self->blockd0.r2.y = DAT_002bc434;
  self->blockd0.r2.z = DAT_002bc438;
  self->blockd0.r2.w = DAT_002bc43c;
  self->blockd0.r3.x = DAT_002bc440;
  self->blockd0.r3.y = DAT_002bc444;
  self->blockd0.r3.z = DAT_002bc448;
  self->blockd0.r3.w = DAT_002bc44c;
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
