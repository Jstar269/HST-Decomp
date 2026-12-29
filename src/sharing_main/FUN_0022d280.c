/* HSTMATCH module=hstp_trans_main.prx start=0x0022d280 end=0x0022d288 symbol=FUN_0022d280 lang=c99 */
/* Clone of src/eboot/FUN_0021dd0c.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0022d280 {
    char pad0[0x1e5];
    u8 unk1e5;
};
u8 FUN_0022d280(struct Unk_0022d280 *param_1)
{
  return param_1->unk1e5;
}
