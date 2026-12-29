/* HSTMATCH module=hstp_trans_main.prx start=0x0028deb0 end=0x0028df98 symbol=FUN_0028deb0 lang=c99 */
/* Clone of src/eboot/node_kind_dispatch_0027cb40.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the node is a PoolEntry of hst/entry_pool.h; the inner null test belongs to the inline that sets the camera; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the entry is tested for null twice, in the function and in the inline Show(), as the game does. */
#include "hst/entry_pool.h"
#include "hst/blend_obj.h"

extern EntryPoolObj *DAT_003f3b10;
extern void FUN_0028d698(BlendObj *, int, PoolEntry *);

/* Sets camera slot unk94 from an entry, when one of its two kinds is in the first or the second group. */
static inline void Show(BlendObj *self, PoolEntry *entry, int otherKind, int pointKind)
{
  if (entry == 0) return;
  if (pointKind == 1 || otherKind == 1 || pointKind == 2 || otherKind == 2)
    FUN_0028d698(DAT_003f3b10->sub, self->unk94, entry);
  else if (pointKind == 5 || otherKind == 5 || pointKind == 6 || otherKind == 6 || pointKind == 7 ||
           otherKind == 7 || pointKind == 8 || otherKind == 8 || pointKind == 9 || otherKind == 9)
    FUN_0028d698(DAT_003f3b10->sub, self->unk94, entry);
}

void FUN_0028deb0(BlendObj *self)
{
  PoolEntry *entry = *self->nodeRef;
  if (entry != 0)
    Show(self, entry, entry->unk20, entry->point_kind);
}
