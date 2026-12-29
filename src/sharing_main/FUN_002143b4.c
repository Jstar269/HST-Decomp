/* HSTMATCH module=hstp_trans_main.prx start=0x002143b4 end=0x002143bc symbol=FUN_002143b4 lang=c99 */
/* Clone of src/eboot/member_pair_update_002059ec_run.cpp (hstclone.py tag u4r3s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002143b4 {
    char pad0[0x48];
    u32 unk48;
};
void FUN_002143b4(struct Unk_002143b4 *param_1,u32 param_2)
{
  param_1->unk48 = param_2;
}
