/* HSTMATCH module=EBOOT.BIN start=0x00049350 end=0x000493d0 symbol=FUN_00049350 lang=c99 */
/* Clone of src/sharing_main/FUN_00049200.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): type both vtables and the relative subobject offset; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_00306f98;
extern u8 DAT_00306fa4;
extern void FUN_00000a00();
extern u32 * FUN_00056cb0();

typedef struct Base {
    void *vtable;
    char pad04[0x1ac];
    int offset;
} Base;

typedef struct Derived {
    Base *base;
    void *vtable;
    char pad08[0x28];
    char sub[];
} Derived;

Derived *FUN_00049350(Derived *param_1,int param_2)
{
  if (param_1 != 0) {
    param_1->vtable = &DAT_00306f98;
    param_1->base->vtable = &DAT_00306fa4;
    param_1->base->offset = param_1->sub - (char *)param_1->base;
    if (param_2 != 0) {
      FUN_00056cb0(param_1->sub,0);
    }
    if (0 < (short)param_2) {
      FUN_00000a00(param_1);
    }
  }
  return param_1;
}
