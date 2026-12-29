/* HSTMATCH module=EBOOT.BIN start=0x00059100 end=0x00059174 symbol=FUN_00059100 lang=c99 */
/* Clone of src/sharing_main/entry_zero_00059de4.c (hstclone.py tag u1ae) corrected by an AI agent (Codex, gpt-6.3-astra): updated rate on a single model track or the inclusive track range, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/char_model.h"

void FUN_00059100(ModelItem *self, int index)
{
  if (index < 0) {
    int i;
    for (i = self->firstTrack; i <= self->lastTrack; i++) {
      self->chan[i].rate = 0.0f;
    }
  } else {
    self->chan[index].rate = 0.0f;
  }
}
