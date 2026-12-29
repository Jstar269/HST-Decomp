/* HSTMATCH module=EBOOT.BIN start=0x000f7558 end=0x000f7680 symbol=FUN_000f7558 lang=c99 data=0x002d81b8 */
/* Ghidra pseudocode (hstgen.py tag a2/v0c) corrected by an AI agent: typed helper arguments and reused the allocation result; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane comes from a shared header, with float members and typed lookups; exact match verified; names and types await human review. Data: its string literals (4 strings, 0x002d81b8-0x002d8204) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/emoji_pane.h"

enum { LAYOUT_SIZE = 0x54 };

extern void *FUN_00000bcc(int size);
extern void FUN_000f6400(EmojiPane *self);
extern void FUN_000f6774(EmojiPane *self, int count);
extern PaneItem *FUN_001026b8(PaneLayer *layer, const char *name);
extern PaneBase *FUN_00102e38(void *memory);
extern void FUN_00103540(PaneBase *pane, float depth);
extern void FUN_001037c8(PaneBase *pane, int priority);
extern PaneLayer *FUN_001039d8(PaneBase *pane, const char *name, int n);
extern void FUN_00104118(PaneBase *pane, const char *file, int rows);

/* Constructor: builds and loads the pane layout, looks up its children and sets the start values. */
EmojiPane *FUN_000f7558(EmojiPane *self)
{
  PaneBase *layout;
  PaneItem *item;

  FUN_000f6400(self);
  layout = FUN_00000bcc(LAYOUT_SIZE);
  if (layout) {
    layout = FUN_00102e38(layout);
  }
  self->layout = layout;
  FUN_00104118(self->layout, "data/menu/inpane/inp_emoji/inpaneinp_emoji.lay", 0);
  FUN_00103540(self->layout, 3099.0f);
  FUN_001037c8(self->layout, -4096);
  FUN_00103540(self->layout, 3099.0f);
  FUN_001037c8(self->layout, -4096);
  FUN_000f6774(self, 0xf);
  self->emoji = FUN_001039d8(self->layout, "emoji", 0);
  item = FUN_001026b8(self->emoji, "inp_info0");
  self->infoRange = item->unk24;
  self->info = item;
  item = FUN_001026b8(self->emoji, "inp_bg0");
  self->bgRange = item->unk24;
  self->bg = item;
  self->unk83c[0] = 20.0f;
  self->unk83c[1] = 0.0f;
  self->unk83c[2] = 5.0f;
  self->unk83c[3] = 0.6f;
  self->unk860[0] = 64.0f;
  self->unk860[1] = 64.0f;
  self->unk860[2] = 64.0f;
  self->unk860[3] = 64.0f;
  return self;
}
