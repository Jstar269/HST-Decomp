/* HSTMATCH module=EBOOT.BIN start=0x00058e50 end=0x00058ec4 symbol=FUN_00058e50 lang=c99 */
/* Clone of src/sharing_main/entry_float_fc_00059b34.c (hstclone.py tag u1ae) corrected by an AI agent (Codex, gpt-6.3-astra): updated unk0c on a single model track or the inclusive track range, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/char_model.h"

void FUN_00058e50(float value, ModelItem *self, int index)
{
  if (index < 0) {
    int i;
    for (i = self->firstTrack; i <= self->lastTrack; i++) {
      self->chan[i].unk0c = value;
    }
  } else {
    self->chan[index].unk0c = value;
  }
}
