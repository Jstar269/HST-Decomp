/* HSTMATCH module=EBOOT.BIN start=0x00058ddc end=0x00058e50 symbol=FUN_00058ddc lang=c99 */
/* Clone of src/sharing_main/entry_byte_00059ac0.c (hstclone.py tag u1ae) corrected by an AI agent (Codex, gpt-6.3-astra): updated unk08 on a single model track or the inclusive track range, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/char_model.h"

void FUN_00058ddc(ModelItem *self, unsigned char value, int index)
{
  if (index < 0) {
    int i;
    for (i = self->firstTrack; i <= self->lastTrack; i++) {
      self->chan[i].unk08 = value;
    }
  } else {
    self->chan[index].unk08 = value;
  }
}
