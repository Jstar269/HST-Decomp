/* HSTMATCH module=hstp_trans_main.prx start=0x001b7a1c end=0x001b7b24 symbol=FUN_001b7a1c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the same text as its twin src/eboot/ui_state_enter_001aa450.cpp; exact match verified; names and types await human review. */
/* Looks up an item id through the context getter (second list cursor), stores a label computed from it into the text widget and updates the frame of the sprite in items[11]; then shows the sprite in items[5] and, when FUN_001b2140(ctx, 3) holds and the context field after the id table is greater than 1, hides it. */
#include "hst/slot_select.h"
#include "hst/selection_panel.h"

extern "C" SlotSelect *FUN_001aa91c(void);
extern "C" int FUN_001b1fc0(SlotSelect *, int);
extern "C" int FUN_001b2140(SlotSelect *, int);
extern "C" const char *FUN_0020d1e0(int, int, int);
extern "C" void FUN_00113a50(EntryText *);
extern "C" void FUN_00105470(EntrySprite *, int);

enum { LABEL_BANK_ITEMS = 5, LABEL_BANK_MISC = 0x13, LABEL_NO_ITEM = 5 };

extern "C" void FUN_001b7a1c(SelectionPanel *o)
{
  SlotSelect *c = FUN_001aa91c();
  int idx = FUN_001b1fc0(FUN_001aa91c(), c->listCursor.index);
  if (idx == -1) {
    const char *v = FUN_0020d1e0(LABEL_BANK_MISC, 0, LABEL_NO_ITEM);
    EntryText *s = o->text;
    s->str = v;
    s->visible = 1;
    FUN_00113a50(s);
    o->items[11].spr->frame = o->items[11].spr->baseFrame + 8;
  } else {
    const char *v = FUN_0020d1e0(LABEL_BANK_ITEMS, 0, idx);
    EntryText *s = o->text;
    s->str = v;
    s->visible = 1;
    FUN_00113a50(s);
    o->items[11].spr->frame = o->items[11].spr->baseFrame + idx;
  }
  EntryItem *item = &o->items[5];
  FUN_00105470(item->spr, 1);
  if (FUN_001b2140(FUN_001aa91c(), 3) != 0 && FUN_001aa91c()->unk388 > 1) {
    FUN_00105470(item->spr, 0);
  }
}
