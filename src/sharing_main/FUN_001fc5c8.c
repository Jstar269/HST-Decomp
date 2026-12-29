/* HSTMATCH module=hstp_trans_main.prx start=0x001fc5c8 end=0x001fc5d8 symbol=FUN_001fc5c8 lang=c99 */
/* Clone of src/eboot/FUN_001ee200.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer to the prize screen of the shared header; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

struct Unk_001fc5c8 {
    char pad00[0xa0];
    PrizeScreen *prize;       /* 0xa0 */
};

extern struct Unk_001fc5c8 *DAT_003e19f0;

PrizeScreen *FUN_001fc5c8(void)
{
  return DAT_003e19f0->prize;
}
