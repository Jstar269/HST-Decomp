/* HSTMATCH module=EBOOT.BIN start=0x001e7b08 end=0x001e7b48 symbol=FUN_001e7b08 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the prize screen comes from its shared header, without a cast; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"
#include "hst/result_page.h"

extern PrizeScreen *FUN_001ee200(void);

void FUN_001e7b08(ResultPage *page)
{
  page->unk2350 = FUN_001ee200()->step + 3;
  page->unk2354 = 0xf;
}
