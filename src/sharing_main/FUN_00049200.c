/* HSTMATCH module=hstp_trans_main.prx start=0x00049200 end=0x00049280 symbol=FUN_00049200 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): type both vtables and the relative subobject offset; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003b0264;
extern u8 DAT_003b0270;
extern void FUN_00000a00();
extern u32 * FUN_00057904();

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

Derived *FUN_00049200(Derived *param_1,int param_2)
{
  if (param_1 != 0) {
    param_1->vtable = &DAT_003b0264;
    param_1->base->vtable = &DAT_003b0270;
    param_1->base->offset = param_1->sub - (char *)param_1->base;
    if (param_2 != 0) {
      FUN_00057904(param_1->sub,0);
    }
    if (0 < (short)param_2) {
      FUN_00000a00(param_1);
    }
  }
  return param_1;
}
