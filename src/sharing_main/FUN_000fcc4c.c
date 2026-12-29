/* HSTMATCH module=hstp_trans_main.prx start=0x000fcc4c end=0x000fcd74 symbol=FUN_000fcc4c lang=c99 data=0x0037ef90 */
/* Clone of src/eboot/FUN_000f7558.c (hstclone.py tag u1r1s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane comes from a shared header, with float members and typed lookups; exact match verified; names and types await human review. Data: its string literals (4 strings, 0x0037ef90-0x0037efdc) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Ghidra pseudocode (hstgen.py tag a2/v0c) corrected by an AI agent: typed helper arguments and reused the allocation result; exact match verified; names and types await human review. */
#include "hst/emoji_pane.h"

enum { LAYOUT_SIZE = 0x54 };

extern void *FUN_00000bcc(int size);
extern void FUN_000fbaf4(EmojiPane *self);
extern void FUN_000fbe68(EmojiPane *self, int count);
extern PaneItem *FUN_00108124(PaneLayer *layer, const char *name);
extern PaneBase *FUN_0010873c(void *memory);
extern void FUN_00108e6c(PaneBase *pane, float depth);
extern void FUN_001090f4(PaneBase *pane, int priority);
extern PaneLayer *FUN_00109304(PaneBase *pane, const char *name, int n);
extern void FUN_00109a44(PaneBase *pane, const char *file, int rows);

/* Constructor: builds and loads the pane layout, looks up its children and sets the start values. */
EmojiPane *FUN_000fcc4c(EmojiPane *self)
{
  PaneBase *layout;
  PaneItem *item;

  FUN_000fbaf4(self);
  layout = FUN_00000bcc(LAYOUT_SIZE);
  if (layout) {
    layout = FUN_0010873c(layout);
  }
  self->layout = layout;
  FUN_00109a44(self->layout, "data/menu/inpane/inp_emoji/inpaneinp_emoji.lay", 0);
  FUN_00108e6c(self->layout, 3099.0f);
  FUN_001090f4(self->layout, -4096);
  FUN_00108e6c(self->layout, 3099.0f);
  FUN_001090f4(self->layout, -4096);
  FUN_000fbe68(self, 0xf);
  self->emoji = FUN_00109304(self->layout, "emoji", 0);
  item = FUN_00108124(self->emoji, "inp_info0");
  self->infoRange = item->unk24;
  self->info = item;
  item = FUN_00108124(self->emoji, "inp_bg0");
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
