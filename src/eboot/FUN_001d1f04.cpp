/* HSTMATCH module=EBOOT.BIN start=0x001d1f04 end=0x001d1f80 symbol=FUN_001d1f04 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5), refined by hstperm.py tag p4 random mutation, then corrected by an AI agent: the loop over the two items is a plain array loop; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the helper is a class pointer, without casts; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/pair_items_obj.h"

struct PairHelper {
  virtual void v0();
  virtual void SetHidden(int hidden);
};

extern "C" {
extern void FUN_000ffb3c(...);
extern void FUN_00103480(PairItemsObj *self);
}

/* Reset: show both items and the helper, and clear the owner's field. */
extern "C" void FUN_001d1f04(PairItemsObj *self)
{
  for (u32 i = 0; i < PAIR_ITEM_COUNT; i++) {
    FUN_000ffb3c(self->items[i], 0);
  }
  self->helper->SetHidden(0);
  (*self->owner)->unk60 = 0;
  FUN_00103480(self);
}
