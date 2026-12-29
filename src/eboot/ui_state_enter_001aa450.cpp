/* HSTMATCH module=EBOOT.BIN start=0x001aa450 end=0x001aa558 symbol=FUN_001aa450 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the selection panel item for both widget calls, and by an AI agent (Claude Code, claude-opus-5-6): name the item before its sprite is used; exact match verified; names and types await human review. */
/* Looks up an item id through the context getter (second list cursor), stores a label computed from it into the text widget and updates the frame of the sprite in items[11]; then shows the sprite in items[5] and, when FUN_001a4b74(ctx, 3) holds and the context field after the id table is greater than 1, hides it. */
#include "hst/slot_select.h"
#include "hst/selection_panel.h"

extern "C" SlotSelect *FUN_0019d474(void);
extern "C" int FUN_001a49f4(SlotSelect *, int);
extern "C" int FUN_001a4b74(SlotSelect *, int);
extern "C" const char *FUN_001fea10(int, int, int);
extern "C" void FUN_0010d4a8(EntryText *);
extern "C" void FUN_000ffb3c(EntrySprite *, int);

enum { LABEL_BANK_ITEMS = 5, LABEL_BANK_MISC = 0x13, LABEL_NO_ITEM = 5 };

extern "C" void FUN_001aa450(SelectionPanel *o)
{
  SlotSelect *c = FUN_0019d474();
  int idx = FUN_001a49f4(FUN_0019d474(), c->listCursor.index);
  if (idx == -1) {
    const char *v = FUN_001fea10(LABEL_BANK_MISC, 0, LABEL_NO_ITEM);
    EntryText *s = o->text;
    s->str = v;
    s->visible = 1;
    FUN_0010d4a8(s);
    o->items[11].spr->frame = o->items[11].spr->baseFrame + 8;
  } else {
    const char *v = FUN_001fea10(LABEL_BANK_ITEMS, 0, idx);
    EntryText *s = o->text;
    s->str = v;
    s->visible = 1;
    FUN_0010d4a8(s);
    o->items[11].spr->frame = o->items[11].spr->baseFrame + idx;
  }
  EntryItem *item = &o->items[5];
  FUN_000ffb3c(item->spr, 1);
  if (FUN_001a4b74(FUN_0019d474(), 3) != 0 && FUN_0019d474()->unk388 > 1) {
    FUN_000ffb3c(item->spr, 0);
  }
}
