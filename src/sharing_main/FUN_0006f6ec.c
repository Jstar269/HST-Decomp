/* HSTMATCH module=hstp_trans_main.prx start=0x0006f6ec end=0x0006f75c symbol=FUN_0006f6ec lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): release the held entry through the embedded registry; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Registry {
    char pad00[0xc];
    char entries[];
} Registry;

typedef struct Holder {
    char pad00[0x4];
    void *entry;
} Holder;

extern Registry *DAT_003daf6c;
extern void FUN_00000a00();
extern void FUN_000700fc();

Holder *FUN_0006f6ec(Holder *param_1,short param_2)
{
  if (param_1 != 0) {
    if ((DAT_003daf6c != 0) && (param_1->entry != 0)) {
      FUN_000700fc(DAT_003daf6c->entries,param_1->entry);
      param_1->entry = 0;
    }
    if (0 < param_2) {
      FUN_00000a00(param_1);
    }
  }
  return param_1;
}
