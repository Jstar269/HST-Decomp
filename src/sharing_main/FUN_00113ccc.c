/* HSTMATCH module=hstp_trans_main.prx start=0x00113ccc end=0x00113cf4 symbol=FUN_00113ccc lang=c99 */
/* Clone of src/eboot/FUN_0010d724.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00113ccc {
    char pad00[0xf8];
    u32 unkf8;                /* 0xf8 */
};

extern void FUN_00107ddc(struct Unk_00113ccc *self);

void FUN_00113ccc(struct Unk_00113ccc *self)
{
  FUN_00107ddc(self);
  self->unkf8 = 0;
}
