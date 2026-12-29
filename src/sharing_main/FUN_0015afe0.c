/* HSTMATCH module=hstp_trans_main.prx start=0x0015afe0 end=0x0015afe8 symbol=FUN_0015afe0 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0015afe0 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0015afe0(struct Unk_0015afe0 *param_1)
{
  return param_1->unk8;
}
