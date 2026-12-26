/* HSTMATCH module=hstp_trans_main.prx start=0x00297a1c end=0x00297ab4 symbol=FUN_00297a1c lang=c99 */
/* Reconstruction by an AI agent: port of flagged_dispatch_0028637c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
extern void FUN_002918a8(const char *, ...);
#include "hst/screen_mgr.h"

extern ScreenMgr *DAT_003ea8ec;
extern void FUN_002918e4(char *text, int b, int c, int d);

/* matching idiom: arg2..arg4 are only forwarded (Ghidra dropped them) */
struct CheckedPages { char pad[16]; ScreenPage **pages; int count; };
static inline ScreenPage *FirstPage(PageList *list)
{
    struct CheckedPages *p = (struct CheckedPages *)list;
    if (!(p->count > 0)) { FUN_002918a8(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019); for (;;) {} }
    return p->pages[0];
}
void FUN_00297a1c(NoticeObj *notice, int arg2, int arg3, int arg4)
{
  notice->unkc5 = 1;
  if (notice->unk4 == 0 &&
      ((FirstPage(DAT_003ea8ec->pageList)->flags & 3) != 0 || DAT_003ea8ec->mode != 6)) {
    FUN_002918e4(notice->text, arg2, arg3, arg4);
  }
}
