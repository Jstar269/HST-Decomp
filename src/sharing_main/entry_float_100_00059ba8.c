/* HSTMATCH module=hstp_trans_main.prx start=0x00059ba8 end=0x00059c1c symbol=FUN_00059ba8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): updated unk10 on a single model track or the inclusive track range, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/char_model.h"

void FUN_00059ba8(float value, ModelItem *self, int index)
{
  if (index < 0) {
    int i;
    for (i = self->firstTrack; i <= self->lastTrack; i++) {
      self->chan[i].unk10 = value;
    }
  } else {
    self->chan[index].unk10 = value;
  }
}
