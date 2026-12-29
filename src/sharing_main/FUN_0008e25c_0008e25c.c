/* HSTMATCH module=hstp_trans_main.prx start=0x0008e25c end=0x0008e2b0 symbol=FUN_0008e25c lang=c99 */
/* Clone of src/eboot/FUN_0008cb14_0008cb14.c: addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): SceneSeq of hst/scene_seq.h and its GetNextSequence(), which the scene change next to it uses too; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/scene_seq.h"

extern u8 DAT_003787a8;
extern u32 DAT_003e1a04;
extern void FUN_0011988c();

/* Requests a sequence change unless it is already current (and not forced). */
void FUN_0008e25c(SceneSeq *seq,int next,int force)
{
  if (seq->next == next && !force) {
    return;
  }
  seq->prev = GetNextSequence(seq);
  seq->next = next;
  seq->change = 1;
  FUN_0011988c(DAT_003e1a04,&DAT_003787a8,0);
}
