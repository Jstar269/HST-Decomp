/* HSTMATCH module=hstp_trans_main.prx start=0x001d4e98 end=0x001d4f60 symbol=FUN_001d4e98 lang=c99 helpers=FUN_001d0468@0x001d0468-0x001d0494 */
/* Reconstruction by an AI agent: port of slot_register_001c6aa0.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d69d8[];
extern const char DAT_002d69c0[];
extern const char DAT_002d69a8[];
#include "hst/gimmick_mgr.h"

extern char DAT_00392400[];
extern void FUN_001d4be0(GimmickMgr *mgr, MgrItem *item);

static void FUN_001d0468(...)
{
}

static inline MgrItem *GetSlot(GimmickMgr *mgr, unsigned int index)
{
  if (!(index < mgr->slot_count)) {
    FUN_001d0468(DAT_002d69d8, DAT_002d69c0, DAT_002d69a8, 100);
    for (;;) {}
  }
  return mgr->slots[index];
}

/* Registers item at slot index (when the index is in range): adds it to the manager, warns if the slot is taken, then stores it. */
void FUN_001d4e98(GimmickMgr *mgr, unsigned int index, int value, MgrItem *item)
{
  FUN_001d4be0(mgr, item);
  if (index < mgr->slot_count) {
    if (GetSlot(mgr, index) != 0) {
      FUN_001d0468(DAT_00392400, index);
    }
    item->index = index;
    item->unk34 = value;
    mgr->slots[index] = item;
  }
}
