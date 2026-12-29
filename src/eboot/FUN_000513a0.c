/* HSTMATCH module=EBOOT.BIN start=0x000513a0 end=0x000513e4 symbol=FUN_000513a0 lang=c99 */
/* Clone of src/sharing_main/FUN_00051d40.c (hstclone.py tag u4r2e): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: expressed the three stores as ascending switch cases; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000513a0 {
    char pad0[0x1c];
    u32 unk1c;
};
void FUN_000513a0(struct Unk_000513a0 *param_1,int param_2)
{
  switch (param_2) {
    case 0: param_1->unk1c = 0x10; break;
    case 1: param_1->unk1c = 0x11; break;
    case 2: param_1->unk1c = 0x12; break;
  }
}
