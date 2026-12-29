/* HSTMATCH module=hstp_trans_main.prx start=0x001dfd08 end=0x001dfd84 symbol=FUN_001dfd08 lang=c++ */
/* Clone of src/eboot/FUN_001d1f04.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the helper is a class pointer, without casts; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/pair_items_obj.h"

struct PairHelper {
  virtual void v0();
  virtual void SetHidden(int hidden);
};

extern "C" {
extern void FUN_00105470(...);
extern void FUN_00108dac(PairItemsObj *self);
}

/* Reset: show both items and the helper, and clear the owner's field. */
extern "C" void FUN_001dfd08(PairItemsObj *self)
{
  for (u32 i = 0; i < PAIR_ITEM_COUNT; i++) {
    FUN_00105470(self->items[i], 0);
  }
  self->helper->SetHidden(0);
  (*self->owner)->unk60 = 0;
  FUN_00108dac(self);
}
