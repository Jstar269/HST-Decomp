/* HSTMATCH module=hstp_trans_main.prx start=0x001e21a8 end=0x001e21b8 symbol=FUN_001e21a8 lang=c99 */
/* Clone of src/eboot/FUN_001d43a4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e21a8 {
    char pad0[0xe];
    u16 unke;
};
bool FUN_001e21a8(struct Unk_001e21a8 *param_1)
{
  return (param_1->unke & 3) != 0;
}
