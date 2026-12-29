/* HSTMATCH module=hstp_trans_main.prx start=0x001dc6fc end=0x001dc704 symbol=FUN_001dc6fc lang=c99 */
/* Clone of src/eboot/FUN_001ce020.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dc6fc {
    char pad0[0x34];
    u32 unk34;
};
u32 FUN_001dc6fc(struct Unk_001dc6fc *param_1)
{
  return param_1->unk34;
}
