/* HSTMATCH module=EBOOT.BIN start=0x00117d70 end=0x00117dd0 symbol=FUN_00117d70 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/replay_buf.h"

void FUN_00117d70(ReplayState *self, int a1, int a2, int a3)
{
  if (a3 != 0) {
    int idx = self->cur_track;
    if (idx >= 0) {
      for (;;) {
        if (self->tracks[idx].flag6c != 0) {
          break;
        }
        if (idx == self->stop_track) {
          break;
        }
        idx = (idx + 8) % 9;
        a1++;
      }
    }
  }
  self->w44 = a1;
  self->w48 = a2;
}
