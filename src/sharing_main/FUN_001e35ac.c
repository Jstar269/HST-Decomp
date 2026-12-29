/* HSTMATCH module=hstp_trans_main.prx start=0x001e35ac end=0x001e35b4 symbol=FUN_001e35ac lang=c99 */
/* Clone of src/eboot/FUN_001cde28.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e35ac {
    char pad0[0x54];
    u8 unk54;
};
u8 FUN_001e35ac(struct Unk_001e35ac *param_1)
{
  return param_1->unk54;
}
