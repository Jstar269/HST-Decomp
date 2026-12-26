/* HSTMATCH module=hstp_trans_main.prx start=0x00297ab4 end=0x00297b90 symbol=FUN_00297ab4 lang=c++ */
/* Reconstruction by an AI agent: port of cleanup_adhoc_context_002863e4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[];
extern "C" void FUN_002918a8(const char *, ...);

#include "hst/screen_mgr.h"

struct RefObj {
  virtual void Release(int);
};
extern "C" unsigned char DAT_003e19f8;
extern "C" void *DAT_003e1e04;
extern "C" ScreenMgr *DAT_003ea8ec;
extern "C" void FUN_000bd848(void *);
extern "C" void FUN_000bdad0(void *);
extern "C" void FUN_00108f54(void *, int);

/* Closes the top page when it is idle in mode 6, then tears down the global ad-hoc session object. */
extern "C" void FUN_00297ab4(void)
{
  if (DAT_003ea8ec->pageList->count <= 0) {
      FUN_002918a8(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
      for (;;) {}
  }
  if (((*DAT_003ea8ec->pageList->pages)->flags & 3) == 0 && DAT_003ea8ec->mode == 6) {
    FUN_00108f54(DAT_003ea8ec,1);
  }
  void *object = DAT_003e1e04;
  if (object != 0) {
    FUN_000bdad0(DAT_003e1e04);
    FUN_000bd848(DAT_003e1e04);
    if (DAT_003e1e04 != 0) {
      if (DAT_003e1e04 != 0) {
      ((RefObj *)DAT_003e1e04)->Release(1);
      }
      DAT_003e1e04 = 0;
    }
    DAT_003e19f8 = 0;
  }
}
