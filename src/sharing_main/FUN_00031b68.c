/* HSTMATCH module=hstp_trans_main.prx start=0x00031b68 end=0x00031b70 symbol=FUN_00031b68 lang=c99 */
/* Clone of src/eboot/FUN_001d0608.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00031b68 {
    char pad0[0x6];
    u16 unk6;
};
u16 FUN_00031b68(struct Unk_00031b68 *param_1)
{
  return param_1->unk6;
}
