/* HSTMATCH module=EBOOT.BIN start=0x0008cb14 end=0x0008cb68 symbol=FUN_0008cb14 lang=c99 */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): one struct type; corrected by an AI agent (Claude Code, claude-opus-5-6): SceneSeq of hst/scene_seq.h and its GetNextSequence(), which the scene change next to it uses too; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/scene_seq.h"

extern u8 DAT_002d26b0;
extern u32 DAT_003386c4;
extern void FUN_00110a78();

/* Requests a sequence change unless it is already current (and not forced). */
void FUN_0008cb14(SceneSeq *seq,int next,int force)
{
  if (seq->next == next && !force) {
    return;
  }
  seq->prev = GetNextSequence(seq);
  seq->next = next;
  seq->change = 1;
  FUN_00110a78(DAT_003386c4,&DAT_002d26b0,0);
}
