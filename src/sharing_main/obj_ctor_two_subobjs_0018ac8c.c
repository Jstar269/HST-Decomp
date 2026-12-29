/* HSTMATCH module=hstp_trans_main.prx start=0x0018ac8c end=0x0018ad48 symbol=FUN_0018ac8c lang=c99 */
/* Clone of src/eboot/obj_ctor_two_subobjs_0017e598.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0c) corrected by an AI agent: typed struct with float globals/fields (lwc1/swc1); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/light_obj.h"

extern float DAT_002d2570;
extern float DAT_002d2574;
extern float DAT_002d2578;
extern float DAT_002d257c;
extern u8 DAT_003b23a0;
extern CameraPose * DAT_003da704;
extern int FUN_0005c2f8();
extern int FUN_0005c688();
extern int FUN_0005c700();

/* Constructor: build both sub-objects, set the default position, and seed the camera's look vector. */
LightObj * FUN_0018ac8c(LightObj *light)
{
  CameraPose *cam;
  u8 temp [LIGHT_SUB_SIZE];
  
  light->vtable = &DAT_003b23a0;
  FUN_0005c2f8(light->sub10);
  FUN_0005c2f8(light->sub2e0);
  light->pos.x = DAT_002d2570;
  light->pos.y = DAT_002d2574;
  light->pos.z = DAT_002d2578;
  light->pos.w = DAT_002d257c;
  FUN_0005c2f8(temp);
  FUN_0005c700(DAT_003da704,temp);
  cam = DAT_003da704;
  DAT_003da704->at.x = 0.0f;
  cam->at.y = 0.0f;
  cam->at.z = -1.0f;
  cam->at.w = 0.0f;
  light->progress = 1.0f;
  light->active = 0;
  FUN_0005c688(temp,0xffffffff);
  return light;
}
