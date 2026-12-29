/* HSTMATCH module=hstp_trans_main.prx start=0x001b7f74 end=0x001b807c symbol=FUN_001b7f74 lang=c99 */
/* Clone of src/eboot/FUN_001aa9a8.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): the two flag checks are nested; exact match verified; names and types await human review. */
#include "hst/entry_panel.h"

extern void FUN_00105470(EntrySprite *, int);
extern EntryMgr *FUN_001aa91c(void);

/* Shows the two sprites of an entry row, hiding them again when the entry is switched off. */
void FUN_001b7f74(EntryPanel *panel, int idx, int selector)
{
  EntryItem *first = &panel->items[selector + 8];
  EntryItem *second = &panel->items[selector + 9];
  int marked = 0;
  EntryMgr *mgr = FUN_001aa91c();
  EntryRec *rec = &mgr->recs[idx];
  if (rec->unka != 0)
    marked = 1;
  FUN_00105470(first->spr, 1);
  FUN_00105470(second->spr, 1);
  mgr = FUN_001aa91c();
  if (mgr->unk2a4 != 0) {
    mgr = FUN_001aa91c();
    if (mgr->flags->unk14[idx] == 0) {
      FUN_00105470(first->spr, 0);
      FUN_00105470(second->spr, 0);
    }
  }
  if (marked != 0)
    FUN_00105470(second->spr, 0);
}
