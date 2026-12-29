/* HSTMATCH module=EBOOT.BIN start=0x001414e4 end=0x001415e8 symbol=FUN_001414e4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index 80-byte sources and fill the 112-byte temporary; corrected by an AI agent (Claude Code, claude-opus-5-6): set the default values in an inline function. MATCH-PENDING matching idiom: the default values of the temporary are set through a pointer to it, the others by its name; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#pragma opt_strength_reduction off
extern void FUN_000ce8e8(void *p);
extern void FUN_00058694(void *p, void *src);
extern void FUN_00067790(void *a, void *b);
extern char DAT_00307564[];
extern char DAT_0030753C[];

/* Default state of a temporary: the frame of `source` and the default parameters. */
static inline void InitItem(BatchItem *item, BatchSource *source)
{
  FUN_000ce8e8(item);
  item->vtable = DAT_00307564;
  FUN_00058694(item->data, source);
  item->unk50 = 0;
  item->unk54 = 0x3f800000;
  item->unk58 = 0x453b8000;
  item->unk5c = 0;
  item->unk60 = 0;
}

void FUN_001414e4(BatchOwner *self, void *arg)
{
  BatchItem item;
  unsigned i;
  BatchItem *temporary;

  i = 0;
  if (self->count == 0) return;
  temporary = &item;
  for (; i < self->count; i++) {
    InitItem(temporary, &self->items[i]);
    item.unk50 = self->items[i].unk40;
    item.unk54 = 0x3f800000;
    item.unk58 = 0x455ac000;
    item.unk60 = 0;
    FUN_00067790(arg, &item);
    item.vtable = DAT_0030753C;
  }
}
