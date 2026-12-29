/* HSTMATCH module=EBOOT.BIN start=0x00058ec4 end=0x00058f38 symbol=FUN_00058ec4 lang=c99 */
/* Clone of src/sharing_main/entry_float_100_00059ba8.c (hstclone.py tag u1ae) corrected by an AI agent (Codex, gpt-6.3-astra): updated unk10 on a single model track or the inclusive track range, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/char_model.h"

void FUN_00058ec4(float value, ModelItem *self, int index)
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
