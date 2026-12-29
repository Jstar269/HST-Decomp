/* HSTMATCH module=hstp_trans_main.prx start=0x0014cb30 end=0x0014cc34 symbol=FUN_0014cb30 lang=c99 */
/* Reconstruction by an AI agent: clone of the source of item_batch_process_001414e4.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Codex, gpt-6.3-astra): index 80-byte sources and fill the 112-byte temporary; corrected by an AI agent (Claude Code, claude-opus-5-6): set the default values in an inline function. MATCH-PENDING matching idiom: the default values of the temporary are set through a pointer to it, the others by its name; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#pragma opt_strength_reduction off
extern void FUN_000d24e4(void *p);
extern void FUN_0005931c(void *p, void *src);
extern void FUN_00068be4(void *a, void *b);
extern char DAT_003b0830[];
extern char DAT_003b0808[];

/* Default state of a temporary: the frame of `source` and the default parameters. */
static inline void InitItem(BatchItem *item, BatchSource *source)
{
  FUN_000d24e4(item);
  item->vtable = DAT_003b0830;
  FUN_0005931c(item->data, source);
  item->unk50 = 0;
  item->unk54 = 0x3f800000;
  item->unk58 = 0x453b8000;
  item->unk5c = 0;
  item->unk60 = 0;
}

void FUN_0014cb30(BatchOwner *self, void *arg)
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
    FUN_00068be4(arg, &item);
    item.vtable = DAT_003b0808;
  }
}
