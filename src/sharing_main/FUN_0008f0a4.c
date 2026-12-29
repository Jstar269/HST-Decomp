/* HSTMATCH module=hstp_trans_main.prx start=0x0008f0a4 end=0x0008f0f0 symbol=FUN_0008f0a4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the scene sequence comes from its shared header; plain comparison in place of a kept old value; exact match verified; names and types await human review. */
#include "hst/scene_seq.h"

struct Unk_0008f0a4 {
    char pad00[0x3c];
    SceneSeq *seq;            /* 0x3c */
};

extern const char DAT_003787a8[];
extern void *DAT_003e1a04;
extern void FUN_0011988c(void *line, const char *text, int force);

/* Requests a scene sequence unless it is the current one. */
void FUN_0008f0a4(struct Unk_0008f0a4 *self, int next)
{
  SceneSeq *seq = self->seq;
  if (seq->next == next) {
    return;
  }
  seq->prev = seq->next;
  seq->next = next;
  seq->change = 1;
  FUN_0011988c(DAT_003e1a04, DAT_003787a8, 0);
}
