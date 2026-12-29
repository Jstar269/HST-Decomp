/* HSTMATCH module=EBOOT.BIN start=0x0008d90c end=0x0008d958 symbol=FUN_0008d90c lang=c99 */
/* Clone of src/sharing_main/FUN_0008f0a4.c (hstclone.py tag c20r): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the scene sequence comes from its shared header; plain comparison in place of a kept old value; exact match verified; names and types await human review. */
#include "hst/scene_seq.h"

struct Unk_0008d90c {
    char pad00[0x3c];
    SceneSeq *seq;            /* 0x3c */
};

extern const char DAT_002d26b0[];
extern void *DAT_003386c4;
extern void FUN_00110a78(void *line, const char *text, int force);

/* Requests a scene sequence unless it is the current one. */
void FUN_0008d90c(struct Unk_0008d90c *self, int next)
{
  SceneSeq *seq = self->seq;
  if (seq->next == next) {
    return;
  }
  seq->prev = seq->next;
  seq->next = next;
  seq->change = 1;
  FUN_00110a78(DAT_003386c4, DAT_002d26b0, 0);
}
