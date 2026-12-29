/* HSTMATCH module=hstp_trans_main.prx start=0x001e6de4 end=0x001e6df4 symbol=FUN_001e6de4 lang=c99 */
/* Clone of src/eboot/FUN_001d9038.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e6de4 {
    char pad0[0x4];
    int unk4;
};
bool FUN_001e6de4(struct Unk_001e6de4 *param_1)
{
  return param_1->unk4 == 1;
}
