/* HSTMATCH module=EBOOT.BIN start=0x000d09a8 end=0x000d0a9c symbol=FUN_000d09a8 lang=c99 */
/* Clone of src/sharing_main/cleanup_objects_by_mode_000d45a4.c (hstclone.py tag u6cr5e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type both model pointers and the active flag; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0xd0];
  u32 unkd0;
} Model;

typedef struct {
  char pad00[0x3c];
  Model *first;
  char pad40[0x9c - 0x40];
  Model *second;
  char pada0[0x10];
  u8 active;
} Owner;

extern void FUN_00058fc0(void *, int);
extern void FUN_0005f110(void *, float);

u32 FUN_000d09a8(Owner *self, int mode)
{
  unsigned char active;
  Model *model;

  switch (mode) {
  case 0:
  case 1:
    break;
  case 0x16:
  case 0xe:
  case 8:
  case 0xc:
  case 9:
  case 10:
    model = self->first;
    if (model != 0) {
      FUN_00058fc0(model,-1);
      FUN_0005f110(model,0.0f);
      model->unkd0 = 0;
      self->first = 0;
    }
    active = self->active;
    if (active != 0) {
      model = self->second;
      FUN_00058fc0(model,-1);
      FUN_0005f110(model,0.0f);
      model->unkd0 = 0;
      self->active = 0;
    }
    break;
  case 0xb:
    break;
  default:
    break;
  }
  return 0;
}
