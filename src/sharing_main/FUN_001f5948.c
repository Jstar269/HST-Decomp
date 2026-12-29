/* HSTMATCH module=hstp_trans_main.prx start=0x001f5948 end=0x001f5988 symbol=FUN_001f5948 lang=c99 */
/* Clone of src/eboot/FUN_001e7730.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the prize screen comes from its shared header, without a cast; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"
#include "hst/result_page.h"

extern PrizeScreen *FUN_001fc5c8(void);

void FUN_001f5948(ResultPage *page)
{
  page->unk2350 = FUN_001fc5c8()->step + 4;
  page->unk2354 = 0xf;
}
