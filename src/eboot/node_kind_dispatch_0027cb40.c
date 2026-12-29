/* HSTMATCH module=EBOOT.BIN start=0x0027cb40 end=0x0027cc28 symbol=FUN_0027cb40 lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the node is a PoolEntry of hst/entry_pool.h; the inner null test belongs to the inline that sets the camera; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the entry is tested for null twice, in the function and in the inline Show(), as the game does. */
#include "hst/entry_pool.h"
#include "hst/blend_obj.h"

extern EntryPoolObj *DAT_0034a7e0;
extern void FUN_0027c328(BlendObj *, int, PoolEntry *);

/* Sets camera slot unk94 from an entry, when one of its two kinds is in the first or the second group. */
static inline void Show(BlendObj *self, PoolEntry *entry, int otherKind, int pointKind)
{
  if (entry == 0) return;
  if (pointKind == 1 || otherKind == 1 || pointKind == 2 || otherKind == 2)
    FUN_0027c328(DAT_0034a7e0->sub, self->unk94, entry);
  else if (pointKind == 5 || otherKind == 5 || pointKind == 6 || otherKind == 6 || pointKind == 7 ||
           otherKind == 7 || pointKind == 8 || otherKind == 8 || pointKind == 9 || otherKind == 9)
    FUN_0027c328(DAT_0034a7e0->sub, self->unk94, entry);
}

void FUN_0027cb40(BlendObj *self)
{
  PoolEntry *entry = *self->nodeRef;
  if (entry != 0)
    Show(self, entry, entry->unk20, entry->point_kind);
}
