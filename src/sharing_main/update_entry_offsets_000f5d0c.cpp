/* HSTMATCH module=hstp_trans_main.prx start=0x000f5d0c end=0x000f5e1c symbol=FUN_000f5d0c lang=c++ */
/* Clone of src/eboot/update_entry_offsets_000f0644.cpp (hstclone.py tag u4r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shift of an item is an inline helper, and the items are read once; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v3) corrected by an AI agent: materialized the inverted u8 gate, typed float fields, and expressed the final virtual call; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/ingame_panes.h"

#define PAIR_COUNT 2
#define DOUBLES_SHIFT 20

struct Rules {
  char pad00[0x45];
  u8 singles;                 /* 0x45 */
};

extern "C" {
extern Rules *DAT_003e1e84;
void FUN_000f5e1c(AcePane *pane);
void FUN_000f6030(AcePane *pane);
void FUN_00105470(PaneQuad *item, int hide);
}

/* The pane as its callers see it: slot 1 is its second virtual function. */
struct AcePaneView {
  virtual void slot0();
  virtual void slot1();
};

static inline bool IsDoubles() { return !DAT_003e1e84->singles; }

static inline void ShiftDown(PaneQuad *item)
{
  item->y0 += DOUBLES_SHIFT;
  item->y1 += DOUBLES_SHIFT;
}

/* Hides the ace pane's items (colour reset) and, in doubles, moves each pair down by 20 pixels. */
extern "C" void FUN_000f5d0c(AcePane *pane)
{
  FUN_000f6030(pane);
  for (int i = 0; i < PAIR_COUNT; i++) {
    if (IsDoubles()) {
      ShiftDown(pane->item.item[i]);
      ShiftDown(pane->item.item[i + 2]);
      pane->item_y.item[i] += DOUBLES_SHIFT;
      pane->item_y.item[i + 2] += DOUBLES_SHIFT;
    }
    FUN_00105470(pane->item.item[i], 1);
    pane->item.item[i]->color = 0x808080;
    FUN_00105470(pane->item.item[i + 2], 1);
    pane->item.item[i + 2]->color = 0x808080;
  }
  FUN_000f5e1c(pane);
  ((AcePaneView *)pane)->slot1();
}
