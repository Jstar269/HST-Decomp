/* HSTMATCH module=EBOOT.BIN start=0x0006e024 end=0x0006e094 symbol=FUN_0006e024 lang=c99 */
/* Clone of src/sharing_main/FUN_0006f6ec.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): release the held entry through the embedded registry; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Registry {
    char pad00[0xc];
    char entries[];
} Registry;

typedef struct Holder {
    char pad00[0x4];
    void *entry;
} Holder;

extern Registry *DAT_00331c2c;
extern void FUN_00000a00();
extern void FUN_0006e93c();

Holder *FUN_0006e024(Holder *param_1,short param_2)
{
  if (param_1 != 0) {
    if ((DAT_00331c2c != 0) && (param_1->entry != 0)) {
      FUN_0006e93c(DAT_00331c2c->entries,param_1->entry);
      param_1->entry = 0;
    }
    if (0 < param_2) {
      FUN_00000a00(param_1);
    }
  }
  return param_1;
}
