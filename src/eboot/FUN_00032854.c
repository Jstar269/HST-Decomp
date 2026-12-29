/* HSTMATCH module=EBOOT.BIN start=0x00032854 end=0x00032860 symbol=FUN_00032854 lang=c99 */
/* Clone of src/sharing_main/FUN_0003287c.c (hstclone.py tag c20r): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

extern int FUN_00032748();

struct Unk_00032854 {
    char pad0[0x4];
    u32 unk4;
    char pad8[0x10];
    char unk18[0x4];
};
void FUN_00032854(struct Unk_00032854 *param_1)
{
  FUN_00032748((int)param_1,param_1->unk4,((int)param_1->unk18));
}
