/* HSTMATCH module=hstp_trans_main.prx start=0x001e6df4 end=0x001e6dfc symbol=FUN_001e6df4 lang=c99 */
/* Clone of src/eboot/FUN_001d9048.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e6df4 {
    char pad0[0xbbc];
    u8 unkbbc;
};
u8 FUN_001e6df4(struct Unk_001e6df4 *param_1)
{
  return param_1->unkbbc;
}
