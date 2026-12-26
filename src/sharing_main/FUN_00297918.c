/* HSTMATCH module=hstp_trans_main.prx start=0x00297918 end=0x00297a1c symbol=FUN_00297918 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_002862a8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
extern void FUN_002918a8(const char *, ...);
/* The shared text lookup uses this module's fallback strings. */
#define DAT_002c0e20 DAT_002d10d4
#define DAT_002c0e1c DAT_002d10d0
#define DAT_002c0e18 DAT_002d10cc
#include "hst/screen_mgr.h"
#include "hst/text_bank_lookup.h"

extern ScreenMgr *DAT_003ea8ec;
extern void FUN_0011e940(ScreenMgr *, int, const char *, int, int);
extern TextBank *FUN_001991d4(int);

struct CheckedPages { char pad[16]; ScreenPage **pages; int count; };
static inline ScreenPage *FirstPage(PageList *list)
{
    struct CheckedPages *p = (struct CheckedPages *)list;
    if (!(p->count > 0)) { FUN_002918a8(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019); for (;;) {} }
    return p->pages[0];
}
void FUN_00297918(NoticeObj *notice)
{
  notice->unkc5 = 1;
  if (notice->unk4 == 0 &&
      ((FirstPage(DAT_003ea8ec->pageList)->flags & 3) != 0 || DAT_003ea8ec->mode != 6)) {
    FUN_0011e940(DAT_003ea8ec, 6, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), 16, 18), 0, 0);
  }
}
